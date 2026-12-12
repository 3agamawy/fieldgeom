// Test helpers for cuts: numbers that are the same on every compiler, a stock with the cusp case
// of C1, and a reference for the distance to a tool that shares no code with the engine.
#pragma once

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <vector>

#include "fieldgeom/core/vec.h"
#include "fieldgeom/graph/graph.h"
#include "fieldgeom/process/stock.h"
#include "fieldgeom/sweep/sweep.h"

namespace fg::test {

// SplitMix64: the same numbers from every standard library.
struct Numbers {
  std::uint64_t state;
  explicit Numbers(std::uint64_t seed) : state(seed) {}
  std::uint64_t next() {
    std::uint64_t z = (state += 0x9E3779B97F4A7C15ULL);
    z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ULL;
    z = (z ^ (z >> 27)) * 0x94D049BB133111EBULL;
    return z ^ (z >> 31);
  }
  double between(double lo, double hi) {
    return lo + (hi - lo) * (static_cast<double>(next() >> 11) * 0x1.0p-53);
  }
  Vec3 in(const Vec3& lo, const Vec3& hi) {
    const double x = between(lo.x, hi.x);
    const double y = between(lo.y, hi.y);
    return {x, y, between(lo.z, hi.z)};
  }
};

// A cube with one corner at the origin.
inline graph::NodeId cube(graph::Graph& g, double size) {
  const graph::NodeId box = g.add(graph::Kind::Box, {}, {size, size, size});
  return g.add(graph::Kind::Transform, {box}, {size / 2, size / 2, size / 2});
}

// The case of docs/specs/C1.md: a cube of 20 mm, a ball end of radius 2 mm, 41 moves along +x
// from x = -4 to 24 at y = 8.0, 8.1, ..., 12.0, the tip at z = 19.
inline std::vector<sweep::Move> cusp_moves() {
  std::vector<sweep::Move> moves;
  for (int j = 0; j <= 40; ++j) {
    const double y = 8.0 + 0.1 * j;
    moves.push_back({{-4.0, y, 19.0}, {24.0, y, 19.0}});
  }
  return moves;
}
inline process::Stock cusp_stock() {
  graph::Graph g;
  const graph::NodeId root = cube(g, 20.0);
  process::Stock stock(g, root);
  stock.cut(sweep::ball_end(2.0, 10.0), cusp_moves());
  return stock;
}

// The workload of docs/specs/C2.md: a ball end over a shallow dome, in a raster. The dome is a
// piece of a sphere, so the cutter locations are a closed form: the middle of the ball is on the
// sphere that is larger by the radius of the ball.
struct Dome {
  double block = 100.0;   // the block is `block` by `block`, from the origin
  double top = 30.0;      // the height of the block
  double sphere = 400.0;  // the radius of the dome
  double apex = 29.0;     // the height of its highest point, over the middle of the block
  double ball = 3.0;      // the radius of the ball end
  int passes = 500;       // along x, at even steps of y, there and back
  int places = 1000;      // the cutter locations of one pass
};
// The height of the dome over (x, y).
inline double dome_height(const Dome& d, double x, double y) {
  const double dx = x - 0.5 * d.block;
  const double dy = y - 0.5 * d.block;
  return d.apex - d.sphere + std::sqrt(d.sphere * d.sphere - dx * dx - dy * dy);
}
// The cutter locations, as the moves from each to the next: passes * places locations.
inline std::vector<sweep::Move> dome_moves(const Dome& d) {
  const auto tip = [&](int pass, int place) {
    const int along = pass % 2 == 0 ? place : d.places - 1 - place;
    const double x = d.block * along / (d.places - 1);
    const double y = d.block * pass / (d.passes - 1);
    const double dx = x - 0.5 * d.block;
    const double dy = y - 0.5 * d.block;
    const double reach = d.sphere + d.ball;
    return Vec3{x, y, d.apex - d.sphere + std::sqrt(reach * reach - dx * dx - dy * dy) - d.ball};
  };
  std::vector<sweep::Move> moves;
  moves.reserve(static_cast<std::size_t>(d.passes) * static_cast<std::size_t>(d.places));
  Vec3 at = tip(0, 0);
  for (int pass = 0; pass < d.passes; ++pass) {
    for (int place = pass == 0 ? 1 : 0; place < d.places; ++place) {
      const Vec3 to = tip(pass, place);
      moves.push_back({at, to});
      at = to;
    }
  }
  return moves;
}
// The tool of that workload: a ball end with 20 mm of flute, in a holder of 12 mm radius.
inline sweep::Profile dome_tool(const Dome& d) {
  return sweep::with_stage(sweep::ball_end(d.ball, 20.0), 12.0, 30.0, SurfaceRole::HolderTaper);
}
// The block of that workload.
inline graph::NodeId dome_block(graph::Graph& g, const Dome& d) {
  const graph::NodeId box = g.add(graph::Kind::Box, {}, {d.block, d.block, d.top});
  return g.add(graph::Kind::Transform, {box}, {d.block / 2, d.block / 2, d.top / 2});
}

// The distance from (r, z) to a tool of one stage with its tip at z = 0, from the outline of the
// tool taken piece by piece: the flat of the end, the arc of the corner, the flank and the top.
// Negative inside. Plain numbers, and none of the engine's formulas.
inline double plain_tool(double radius, double corner, double length, double r, double z) {
  const auto to_segment = [](double px, double py, double ax, double ay, double bx, double by) {
    const double dx = bx - ax;
    const double dy = by - ay;
    const double len2 = dx * dx + dy * dy;
    const double t =
        len2 > 0.0 ? std::clamp(((px - ax) * dx + (py - ay) * dy) / len2, 0.0, 1.0) : 0.0;
    return std::hypot(px - ax - t * dx, py - ay - t * dy);
  };
  r = std::fabs(r);
  const double w = radius - corner;
  double d = std::min({to_segment(r, z, 0.0, 0.0, w, 0.0),                // the flat of the end
                       to_segment(r, z, radius, corner, radius, length),  // the flank
                       to_segment(r, z, 0.0, length, radius, length)});   // the top
  if (corner > 0.0) {
    // The arc from (w, 0) to (radius, corner) about (w, corner).
    const double ux = r - w;
    const double uy = z - corner;
    if (ux >= 0.0 && uy <= 0.0) {
      d = std::min(d, std::fabs(std::hypot(ux, uy) - corner));
    }
  }
  const bool in_corner = r > w && z < corner;
  const bool inside = z >= 0.0 && z <= length && r <= radius &&
                      (!in_corner || std::hypot(r - w, z - corner) <= corner);
  return inside ? -d : d;
}

// The least of that distance over a straight move of the tip, at point p: places along the
// move, then a search around the best of them. The distance along a straight move is convex, so
// the least lies next to the best place, and the search closes in on it.
inline double plain_swept(double radius, double corner, double length, const sweep::Move& mv,
                          const Vec3& p) {
  const auto at = [&](double t) {
    const Vec3 q = p - (mv.from + t * (mv.to - mv.from));
    return plain_tool(radius, corner, length, std::hypot(q.x, q.y), q.z);
  };
  constexpr int kPlaces = 24;
  int best = 0;
  double least = at(0.0);
  for (int i = 1; i <= kPlaces; ++i) {
    const double v = at(static_cast<double>(i) / kPlaces);
    if (v < least) {
      least = v;
      best = i;
    }
  }
  double a = std::max(0.0, static_cast<double>(best - 1) / kPlaces);
  double b = std::min(1.0, static_cast<double>(best + 1) / kPlaces);
  for (int round = 0; round < 70; ++round) {
    const double x1 = a + (b - a) / 3.0;
    const double x2 = b - (b - a) / 3.0;
    const bool left = at(x1) < at(x2);
    (left ? b : a) = left ? x2 : x1;
  }
  return std::min({least, at(a), at(b), at(0.5 * (a + b))});
}

// The workload of C2 in small: 20,000 cutter locations over a dome of 30 mm.
inline Dome small_dome() {
  Dome d;
  d.block = 30.0;
  d.top = 12.0;
  d.sphere = 120.0;
  d.apex = 11.0;
  d.passes = 100;
  d.places = 200;
  return d;
}

// A tool and moves of every kind: level, slanted, straight down and up, crossing what was cut
// before, and jumps to another place.
struct Scene {
  sweep::Profile tool;
  std::vector<sweep::Move> moves;
};
inline Scene random_scene(Numbers& rng) {
  Scene s;
  const double radius = rng.between(1.0, 5.0);
  switch (rng.next() % 3) {
    case 0:
      s.tool = sweep::ball_end(radius, rng.between(8.0, 25.0));
      break;
    case 1:
      s.tool = sweep::flat_end(radius, rng.between(8.0, 25.0));
      break;
    default:
      s.tool = sweep::bull_nose(radius, rng.between(0.1, 0.9) * radius, rng.between(8.0, 25.0));
  }
  if (rng.next() % 2 == 0) {
    s.tool = sweep::with_stage(s.tool, radius + rng.between(0.0, 4.0), rng.between(5.0, 30.0),
                               SurfaceRole::Shank);
  }
  if (rng.next() % 3 == 0) {
    s.tool = sweep::with_stage(s.tool, radius + rng.between(4.0, 12.0), rng.between(10.0, 40.0),
                               SurfaceRole::HolderTaper);
  }
  const int count = 20 + static_cast<int>(rng.next() % 180);
  Vec3 at = rng.in({0, 0, 60}, {100, 100, 100});
  for (int k = 0; k < count; ++k) {
    Vec3 to = at;
    switch (rng.next() % 6) {
      case 0:  // level, long
        to = {rng.between(0, 100), rng.between(0, 100), at.z};
        break;
      case 1:  // level, short
        to = {at.x + rng.between(-3, 3), at.y + rng.between(-3, 3), at.z};
        break;
      case 2:  // straight down or up
        to = {at.x, at.y, rng.between(55, 105)};
        break;
      case 3:  // a jump: the next move starts somewhere else
        at = rng.in({0, 0, 60}, {100, 100, 100});
        to = at + Vec3{rng.between(-6, 6), rng.between(-6, 6), rng.between(-6, 6)};
        break;
      default:  // slanted
        to = {at.x + rng.between(-15, 15), at.y + rng.between(-15, 15), rng.between(60, 100)};
    }
    s.moves.push_back({at, to});
    at = to;
  }
  return s;
}

}  // namespace fg::test
