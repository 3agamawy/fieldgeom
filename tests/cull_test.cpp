// C2 on the float64 reference: an index of the moves that changes no answer
// (docs/specs/C2.md, marks 168 to 170 and 175).
#include <gtest/gtest.h>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <map>
#include <vector>

#include "cut_support.h"
#include "fieldgeom/compile/program.h"
#include "fieldgeom/eval/evaluator.h"
#include "fieldgeom/process/stock.h"
#include "fieldgeom/sweep/sweep.h"

namespace {

using namespace fg;
using fg::test::Dome;
using fg::test::Numbers;
using fg::test::Scene;
using fg::test::small_dome;

std::uint64_t bits(double x) {
  std::uint64_t b = 0;
  std::memcpy(&b, &x, 8);
  return b;
}
bool same(double a, double b) { return bits(a) == bits(b); }
bool same(const Interval& a, const Interval& b) {
  return same(a.lo(), b.lo()) && same(a.hi(), b.hi());
}
bool same(const Vec3& a, const Vec3& b) {
  return same(a.x, b.x) && same(a.y, b.y) && same(a.z, b.z);
}
bool same(const sweep::SweptSample& a, const sweep::SweptSample& b) {
  return same(a.value, b.value) && a.lower_ok == b.lower_ok && a.upper_ok == b.upper_ok &&
         a.has_closest == b.has_closest &&
         (!a.has_closest || (same(a.closest.x, b.closest.x) && same(a.closest.y, b.closest.y) &&
                             same(a.closest.z, b.closest.z))) &&
         same(a.gradient, b.gradient) && a.move == b.move && a.stage == b.stage;
}
bool same(const eval::Sample& a, const eval::Sample& b) {
  return same(a.value, b.value) && same(a.error_bound, b.error_bound) &&
         same(a.gradient, b.gradient) && a.patch == b.patch && a.status == b.status;
}

// Mark 168: with the index and with every entry asked, the same bits.
TEST(Cull, TheIndexChangesNoBit) {
  Numbers rng(0x5eed0168);
  int differ = 0;
  std::uint64_t points = 0;
  std::uint64_t boxes = 0;
  std::uint64_t asked = 0;
  std::uint64_t entries = 0;
  constexpr int kScenes = 40;
  for (int n = 0; n < kScenes; ++n) {
    const Scene s = test::random_scene(rng);
    // The swept solid by itself.
    const auto swept = sweep::Swept::make(s.tool, s.moves);
    ASSERT_NE(swept, nullptr);
    const auto every = swept->asking_every_move();
    // And as a cut of a stock, through the compiled program: what a caller gets.
    graph::Graph g;
    const graph::NodeId root = test::cube(g, 100.0);
    process::Stock stock(g, root);
    ASSERT_TRUE(stock.cut(s.tool, s.moves));
    process::Stock stock_all = stock;
    stock_all.ask_every_move(true);
    const auto fast = stock.program();
    const auto all = stock_all.program();
    ASSERT_NE(fast.program, nullptr);
    ASSERT_NE(all.program, nullptr);
    for (int i = 0; i < 150; ++i) {
      const Vec3 p = rng.in({-10, -10, 40}, {110, 110, 125});
      differ += same(swept->eval(p), every->eval(p)) ? 0 : 1;
      differ +=
          same(eval::evaluate(*fast.program, p).sample, eval::evaluate(*all.program, p).sample) ? 0
                                                                                                : 1;
      asked += swept->asked(p).entries;
      entries += s.moves.size() * s.tool.stages.size();
      ++points;
      const Vec3 h = rng.in({0.01, 0.01, 0.01}, {5, 5, 5});
      const IVec3 box(Box3{p - h, p + h});
      const sweep::SweptRange ra = swept->range(box);
      const sweep::SweptRange rb = every->range(box);
      differ += same(ra.value, rb.value) && ra.lower_ok == rb.lower_ok && ra.upper_ok == rb.upper_ok
                    ? 0
                    : 1;
      differ +=
          eval::field_range(*fast.program, box) == eval::field_range(*all.program, box) ? 0 : 1;
      ++boxes;
    }
  }
  EXPECT_EQ(differ, 0);
  EXPECT_LT(asked, entries / 4);  // and entries were left out
  std::printf(
      "the index changes no bit: %d scenes, %llu points and %llu boxes, each as a swept solid and "
      "as a cut of a stock, %d answers differ; %.1f%% of the entries asked\n",
      kScenes, static_cast<unsigned long long>(points), static_cast<unsigned long long>(boxes),
      differ, 100.0 * static_cast<double>(asked) / static_cast<double>(entries));
}

// Mark 169. Every entry that the index left out at a point is asked by itself: no index, no
// box, no order. It would have changed the answer if it is nearer than the answer says, if it
// would be named in its place, or if its lower end is below the answer's.
struct LeftOut {
  std::uint64_t entries = 0;  // left out, and asked here
  std::uint64_t nearer = 0;
  std::uint64_t record = 0;
  std::uint64_t lower = 0;
  std::uint64_t asked = 0;  // asked by the index
};
void ask_what_was_left_out(const sweep::Swept& swept, const Vec3& p, std::vector<char>& was_asked,
                           std::vector<sweep::Entry>& which, LeftOut& out) {
  const sweep::SweepMethod& method = sweep::linear_move_sweep();
  const std::size_t stages = swept.tool().stages.size();
  which.clear();
  swept.asked(p, &which);
  const sweep::SweptField f = swept.field(p);
  was_asked.assign(swept.moves().size() * stages, 0);
  for (const sweep::Entry& e : which) was_asked[e.move * stages + e.stage] = 1;
  out.asked += which.size();
  for (std::size_t j = 0; j < swept.moves().size(); ++j) {
    const IVec3 q = IVec3(p) - IVec3(swept.moves()[j].from);
    for (std::size_t k = 0; k < stages; ++k) {
      if (was_asked[j * stages + k] != 0) continue;
      const Interval g = method.eval(swept.tool().stages[k], q, swept.spans()[j]).value;
      ++out.entries;
      out.nearer += g.hi() < f.value.hi() ? 1 : 0;
      out.record += g.hi() == f.value.hi() && (j < f.move || (j == f.move && k < f.stage)) ? 1 : 0;
      out.lower += g.lo() < f.value.lo() ? 1 : 0;
    }
  }
}

// On the small workload. The whole workload, 500,000 cutter locations and 10,000 points, is the
// benchmark c2.raster.
TEST(Cull, NoMoveLeftOutWouldHaveChangedTheAnswer) {
  const Dome d = small_dome();
  const auto swept = sweep::Swept::make(test::dome_tool(d), test::dome_moves(d));
  ASSERT_NE(swept, nullptr);
  Numbers rng(0x5eed0169);
  LeftOut out;
  std::vector<char> was_asked;
  std::vector<sweep::Entry> which;
  constexpr int kPoints = 300;
  for (int i = 0; i < kPoints; ++i) {
    const double x = rng.between(-2, d.block + 2);
    const double y = rng.between(-2, d.block + 2);
    // Most of them near the surface that was cut, some anywhere.
    const double z =
        i % 5 == 0 ? rng.between(-5, 70) : test::dome_height(d, x, y) + rng.between(-2.0, 2.0);
    ask_what_was_left_out(*swept, {x, y, z}, was_asked, which, out);
  }
  EXPECT_EQ(out.nearer, 0U);
  EXPECT_EQ(out.record, 0U);
  EXPECT_EQ(out.lower, 0U);
  const std::size_t entries = swept->moves().size() * swept->tool().stages.size();
  EXPECT_EQ(out.entries + out.asked, entries * kPoints);
  std::printf(
      "no false cull, small workload: %zu moves, %zu entries, %d points; %llu entries left out, "
      "each asked by itself: nearer than the answer %llu, would be named in its place %llu, a "
      "lower end below the answer's %llu; %.1f entries asked for a point\n",
      swept->moves().size(), entries, kPoints, static_cast<unsigned long long>(out.entries),
      static_cast<unsigned long long>(out.nearer), static_cast<unsigned long long>(out.record),
      static_cast<unsigned long long>(out.lower), static_cast<double>(out.asked) / kPoints);
}

// Mark 170: a body held against the stock. "Stays clear by at least this much" is said only
// where the bound of the answer proves it, and with and without the index it is the same answer.
TEST(Cull, NoContactIsMissed) {
  const Dome d = small_dome();
  graph::Graph g;
  const graph::NodeId root = test::dome_block(g, d);
  process::Stock stock(g, root);
  const std::vector<sweep::Move> moves = test::dome_moves(d);
  ASSERT_TRUE(stock.cut(test::dome_tool(d), moves));
  process::Stock stock_all = stock;
  stock_all.ask_every_move(true);
  const auto fast = stock.program();
  const auto all = stock_all.program();
  ASSERT_NE(fast.program, nullptr);
  ASSERT_NE(all.program, nullptr);

  // Is x in the material: in the block, and in no place the ball end took. Plain numbers and
  // none of the engine's formulas (cut_support.h). Only for points below the holder.
  const auto in_material = [&](const Vec3& x) {
    if (x.x < 0 || x.x > d.block || x.y < 0 || x.y > d.block || x.z < 0 || x.z > d.top) {
      return false;
    }
    for (const sweep::Move& mv : moves) {
      if (std::fabs(mv.from.x - x.x) > d.ball + 1.0 || std::fabs(mv.from.y - x.y) > d.ball + 1.0) {
        continue;
      }
      if (test::plain_swept(d.ball, d.ball, 20.0, mv, x) < 0.0) {
        return false;
      }
    }
    return true;
  };

  Numbers rng(0x5eed0170);
  int differ = 0;
  int clear = 0;
  int touches = 0;
  int unproven = 0;  // called clear by a value whose bound does not prove it
  int wrong = 0;     // called clear, and a point of the body is in the material
  double least = INFINITY;
  constexpr int kPlacements = 240;
  for (int i = 0; i < kPlacements; ++i) {
    // A ball of radius `body` with its middle at c, near the surface that was cut.
    const double body = rng.between(0.3, 2.5);
    const double x = rng.between(4.0, d.block - 4.0);
    const double y = rng.between(4.0, d.block - 4.0);
    const Vec3 c{x, y, test::dome_height(d, x, y) + rng.between(-1.0, 6.0)};
    const eval::Sample a = eval::evaluate(*fast.program, c).sample;
    const eval::Sample b = eval::evaluate(*all.program, c).sample;
    const process::Answer above_a = process::is_above(a, body);
    const process::Answer above_b = process::is_above(b, body);
    differ += same(a, b) && above_a == above_b ? 0 : 1;
    if (above_a != process::Answer::Yes) {
      ++touches;  // contact, or no proof that there is none
      continue;
    }
    ++clear;
    const double by = a.value - a.error_bound - body;
    least = std::min(least, by);
    unproven += process::claim_of(a) == process::Claim::CannotSay || !(by > 0.0) ? 1 : 0;
    // The body itself, point by point.
    for (int k = 0; k < 6; ++k) {
      Vec3 u = rng.in({-1, -1, -1}, {1, 1, 1});
      const double len = norm(u);
      if (!(len > 1e-3)) continue;
      wrong += in_material(c + (0.999 * body / len) * u) ? 1 : 0;
    }
  }
  EXPECT_EQ(differ, 0);
  EXPECT_EQ(unproven, 0);
  EXPECT_EQ(wrong, 0);
  EXPECT_GT(clear, 50);
  EXPECT_GT(touches, 50);
  std::printf(
      "no missed contact: %d placements of a ball against the stock, %d stay clear (by at least "
      "%.3e mm, each proven by its bound), %d touch or cannot be proven clear; with and without "
      "the index %d differ; points of a clear body found in the material %d\n",
      kPlacements, clear, least, touches, differ, wrong);
}

// The tree itself: every entry once, every box inside the boxes above it, the earliest move of
// a branch, and the first move of a place.
TEST(Cull, TheTreeHoldsEveryEntryOnce) {
  Numbers rng(0x5eed0171);
  const Scene s = test::random_scene(rng);
  const auto swept = sweep::Swept::make(s.tool, s.moves);
  ASSERT_NE(swept, nullptr);
  const sweep::MoveIndex& index = swept->index();
  const auto nodes = index.nodes();
  const auto entries = index.entries();
  const auto boxes = index.boxes();
  const auto rounds = index.rounds();
  ASSERT_EQ(rounds.size(), entries.size());
  ASSERT_EQ(entries.size(), s.moves.size() * s.tool.stages.size());
  ASSERT_EQ(boxes.size(), entries.size());
  std::map<std::pair<std::uint32_t, std::uint32_t>, int> seen;
  for (const sweep::Entry& e : entries) ++seen[{e.move, e.stage}];
  EXPECT_EQ(seen.size(), entries.size());
  const auto inside = [](const Box3& a, const Box3& b) {
    return b.lo.x <= a.lo.x && b.lo.y <= a.lo.y && b.lo.z <= a.lo.z && a.hi.x <= b.hi.x &&
           a.hi.y <= b.hi.y && a.hi.z <= b.hi.z;
  };
  std::size_t in_leaves = 0;
  int bad = 0;
  for (std::size_t i = 0; i < nodes.size(); ++i) {
    const sweep::IndexNode& n = nodes[i];
    if (n.count > 0) {
      EXPECT_LE(n.count, sweep::kLeafEntries);
      in_leaves += n.count;
      std::uint32_t earliest = entries[n.first].move;
      for (std::uint32_t k = n.first; k < n.first + n.count; ++k) {
        bad += inside(boxes[k], n.box) && rounds[k] <= n.round ? 0 : 1;
        earliest = std::min(earliest, entries[k].move);
      }
      bad += earliest == n.earliest ? 0 : 1;
    } else {
      ASSERT_LT(i + 1, nodes.size());
      ASSERT_LT(n.second, nodes.size());
      bad += inside(nodes[i + 1].box, n.box) && inside(nodes[n.second].box, n.box) ? 0 : 1;
      bad += std::max(nodes[i + 1].round, nodes[n.second].round) == n.round ? 0 : 1;
      bad += std::min(nodes[i + 1].earliest, nodes[n.second].earliest) == n.earliest ? 0 : 1;
    }
  }
  EXPECT_EQ(in_leaves, entries.size());
  EXPECT_EQ(bad, 0);
  const sweep::IndexStats stats = index.stats();
  EXPECT_EQ(stats.entries, entries.size());
  EXPECT_EQ(stats.nodes, nodes.size());

  // The first move of a place, against a look at every box.
  int first_differs = 0;
  for (int i = 0; i < 300; ++i) {
    const Vec3 p = rng.in({-10, -10, 40}, {110, 110, 125});
    const Vec3 h = rng.in({0.01, 0.01, 0.01}, {6, 6, 6});
    const Box3 box{p - h, p + h};
    // An entry reaches the box when the two boxes are no farther apart than its `round`. One
    // that is within a hair of that is left to either side.
    std::size_t first = s.moves.size();
    std::size_t maybe = s.moves.size();
    for (std::size_t k = 0; k < entries.size(); ++k) {
      const Box3& b = boxes[k];
      const double gx = std::max({0.0, b.lo.x - box.hi.x, box.lo.x - b.hi.x});
      const double gy = std::max({0.0, b.lo.y - box.hi.y, box.lo.y - b.hi.y});
      const double gz = std::max({0.0, b.lo.z - box.hi.z, box.lo.z - b.hi.z});
      const bool meet = gx == 0.0 && gy == 0.0 && gz == 0.0;
      const double gap = std::sqrt(gx * gx + gy * gy + gz * gz) - rounds[k];
      if (meet || gap < -1e-9) first = std::min<std::size_t>(first, entries[k].move);
      if (meet || gap < 1e-9) maybe = std::min<std::size_t>(maybe, entries[k].move);
    }
    const std::size_t got = swept->first_move_in(IVec3(box));
    first_differs += maybe <= got && got <= first ? 0 : 1;
  }
  EXPECT_EQ(first_differs, 0);
  std::printf("the tree: %zu entries in %zu nodes, %zu leaves, %zu deep, %zu bytes\n",
              stats.entries, stats.nodes, stats.leaves, stats.depth, stats.bytes);
}

// The method for moves that are not level, against the method of the first milestone: both
// enclose the same number, so they must meet, and the new one is the narrower.
TEST(Sweep, ThePlanesAgreeWithTheChords) {
  Numbers rng(0x5eed0172);
  const sweep::SweepMethod& planes = sweep::linear_move_sweep();
  const sweep::SweepMethod& chords = sweep::chord_move_sweep();
  int apart = 0;
  double widest = 0.0;
  double widest_chords = 0.0;
  double widest_inside = 0.0;
  constexpr int kTries = 20000;
  for (int i = 0; i < kTries; ++i) {
    const double radius = rng.between(0.5, 8.0);
    const double corner =
        i % 3 == 0 ? radius : (i % 3 == 1 ? 0.0 : rng.between(0.05, 0.95) * radius);
    const sweep::Profile tool = sweep::bull_nose(radius, corner, rng.between(radius + 1.0, 40.0));
    const sweep::Stage& stage = tool.stages[0];
    const Vec3 q = rng.in({-30, -30, -20}, {30, 30, 60});
    Vec3 m = rng.in({-25, -25, -25}, {25, 25, 25});
    if (i % 7 == 0) m = {0.0, 0.0, m.z};  // straight down or up
    if (m.z == 0.0) continue;             // level moves have their closed form
    const Interval a = planes.eval(stage, IVec3(q), IVec3(m)).value;
    const Interval b = chords.eval(stage, IVec3(q), IVec3(m)).value;
    apart += a.hi() < b.lo() || b.hi() < a.lo() ? 1 : 0;
    (a.hi() > 0.0 ? widest : widest_inside) =
        std::max(a.hi() > 0.0 ? widest : widest_inside, a.hi() - a.lo());
    widest_chords = std::max(widest_chords, b.hi() - b.lo());
  }
  EXPECT_EQ(apart, 0);
  EXPECT_LE(widest, 1e-9);
  std::printf(
      "planes against chords: %d moves that are not level, %d enclosures apart; widest "
      "enclosure of the planes %.3e mm outside the tool and %.3e mm inside it, of the chords "
      "%.3e mm\n",
      kTries, apart, widest, widest_inside, widest_chords);
}

// How far a stage reaches in a direction, against points all along its outline.
TEST(Sweep, TheSupportIsTheFarthestPointOfAStage) {
  Numbers rng(0x5eed0173);
  int beyond = 0;
  double slack = 0.0;
  for (int i = 0; i < 400; ++i) {
    const double radius = rng.between(0.5, 8.0);
    const double corner =
        i % 3 == 0 ? radius : (i % 3 == 1 ? 0.0 : rng.between(0.05, 0.95) * radius);
    const double length = rng.between(radius + 1.0, 40.0);
    const sweep::Stage stage = sweep::bull_nose(radius, corner, length).stages[0];
    const double angle = rng.between(-3.14159, 3.14159) / 2.0;
    const double nr = std::cos(angle);  // at or above 0
    const double nz = std::sin(angle);
    const Interval support = sweep::stage_support(stage, Interval(nr), Interval(nz));
    // The outline: the flat of the end, the arc, the flank, the top.
    double most = -INFINITY;
    const double w = radius - corner;
    constexpr int kSteps = 4000;
    for (int k = 0; k <= kSteps; ++k) {
      const double t = static_cast<double>(k) / kSteps;
      const double arc = t * 1.5707963267948966;
      most = std::max({most, nr * (t * w),
                       nr * (w + corner * std::sin(arc)) + nz * (corner - corner * std::cos(arc)),
                       nr * radius + nz * (corner + t * (length - corner)),
                       nr * (t * radius) + nz * length});
    }
    beyond += most > support.hi() + 1e-12 ? 1 : 0;
    slack = std::max(slack, support.lo() - most);
  }
  EXPECT_EQ(beyond, 0);
  EXPECT_LE(slack, 1e-5);
  std::printf(
      "support of a stage: 400 stages and directions, points beyond it %d, it is beyond "
      "the farthest point by at most %.3e mm\n",
      beyond, slack);
}

// Mark 175: the same bits from both compilers. The number is the same in both runs.
TEST(Cull, TheBitsAreTheSameOnEveryCompiler) {
  const Dome d = small_dome();
  const auto swept = sweep::Swept::make(test::dome_tool(d), test::dome_moves(d));
  ASSERT_NE(swept, nullptr);
  std::uint64_t hash = 0xcbf29ce484222325ULL;
  const auto feed = [&](std::uint64_t x) {
    for (int i = 0; i < 8; ++i) {
      hash = (hash ^ ((x >> (8 * i)) & 0xffU)) * 0x100000001b3ULL;
    }
  };
  const sweep::IndexStats stats = swept->index().stats();
  feed(stats.nodes);
  feed(stats.depth);
  for (const sweep::IndexNode& n : swept->index().nodes()) {
    feed(bits(n.box.lo.x) ^ bits(n.box.hi.z) ^ bits(n.round));
    feed(n.second + n.first + n.count + n.earliest);
  }
  Numbers rng(0x5eed0175);
  for (int i = 0; i < 2000; ++i) {
    const double x = rng.between(-2, d.block + 2);
    const double y = rng.between(-2, d.block + 2);
    const Vec3 p{x, y, test::dome_height(d, x, y) + rng.between(-3.0, 3.0)};
    const sweep::SweptSample s = swept->eval(p);
    feed(bits(s.value.lo()));
    feed(bits(s.value.hi()));
    feed(bits(s.gradient.x) ^ bits(s.gradient.y) ^ bits(s.gradient.z));
    feed((static_cast<std::uint64_t>(s.move) << 20) + s.stage + (s.lower_ok ? 1U << 30 : 0U) +
         (s.has_closest ? 1U << 31 : 0U));
    const Vec3 h = rng.in({0.01, 0.01, 0.01}, {1, 1, 1});
    const sweep::SweptRange r = swept->range(IVec3(Box3{p - h, p + h}));
    feed(bits(r.value.lo()));
    feed(bits(r.value.hi()));
  }
  std::printf("the bits of the small workload: tree and 2000 answers and ranges, %016llx\n",
              static_cast<unsigned long long>(hash));
  EXPECT_EQ(hash, 0xa52ab20f0b03bbcaULL);
}

}  // namespace
