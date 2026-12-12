// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
#include "fieldgeom/dfm/dfm.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <map>
#include <numbers>
#include <utility>

#include "fieldgeom/query/curvature.h"

namespace fg::dfm {
namespace {

constexpr double kInf = std::numeric_limits<double>::infinity();

void ask(const eval::Evaluator& evaluator, std::span<const Vec3> points, bool gradient,
         std::vector<eval::Sample>& out, std::uint64_t& asked) {
  out.resize(points.size());
  eval::EvalOptions how;
  how.gradient = gradient;
  const std::size_t batch = std::max<std::size_t>(1, evaluator.batch());
  for (std::size_t at = 0; at < points.size(); at += batch) {
    const std::size_t count = std::min(batch, points.size() - at);
    evaluator.eval(points.subspan(at, count), how, std::span<eval::Sample>(out).subspan(at, count));
  }
  asked += points.size();
}

double size_of(const compile::Program& program) {
  const double d = norm(program.bounds.hi - program.bounds.lo);
  return std::isfinite(d) && d > 0.0 ? d : 100.0;
}

Vec3 unit(const Vec3& v) {
  const double l = norm(v);
  return l > 0.0 && std::isfinite(l) ? v / l : v;
}

// A straight line followed through the air (or, with `inside`, through the material) in steps
// that the field proves free, until the surface is met or the line has run out.
struct Line {
  Vec3 origin;
  Vec3 way;  // of length 1
  double t_max = 0.0;
};
struct Stop {
  double t = 0.0;
  bool met = false;     // the surface is within `hit` of the place at t, or was passed there
  bool unsure = false;  // too many steps, or the field had no answer: counted as met
  double first = 0.0;   // how far the line's first place is from the surface, on the side asked
  eval::Sample sample;  // the field at the place it stopped
};
void follow(const Body& body, std::span<const Line> lines, double hit, bool inside,
            std::vector<Stop>& out, std::uint64_t& asked, JobContext& job) {
  out.assign(lines.size(), Stop{});
  std::vector<std::uint32_t> active(lines.size());
  for (std::uint32_t i = 0; i < lines.size(); ++i) active[i] = i;
  std::vector<Vec3> points;
  std::vector<eval::Sample> samples;
  std::vector<std::uint32_t> next;
  for (int round = 0; round < 20000 && !active.empty(); ++round) {
    if (job.cancelled()) break;
    points.resize(active.size());
    for (std::size_t q = 0; q < active.size(); ++q) {
      const Line& l = lines[active[q]];
      points[q] = l.origin + out[active[q]].t * l.way;
    }
    ask(*body.evaluator, points, false, samples, asked);
    next.clear();
    for (std::size_t q = 0; q < active.size(); ++q) {
      const std::uint32_t i = active[q];
      Stop& s = out[i];
      s.sample = samples[q];
      if (samples[q].status == eval::Status::Unknown || !std::isfinite(samples[q].value)) {
        s.met = true;
        s.unsure = true;
        continue;
      }
      const double free = (inside ? -samples[q].value : samples[q].value);
      if (round == 0) s.first = free;
      if (free <= hit) {
        s.met = true;
        continue;
      }
      s.t += std::max(free - samples[q].error_bound, 0.5 * hit);
      if (s.t >= lines[i].t_max) {
        s.t = lines[i].t_max;
        continue;  // ran out: nothing met
      }
      next.push_back(i);
    }
    active.swap(next);
  }
  for (const std::uint32_t i : active) {
    out[i].met = true;
    out[i].unsure = true;
  }
}

// How far along the line p + t way it is to the outside of the box. 0 when p is outside it.
double leaves(const Box3& box, const Vec3& p, const Vec3& way) {
  double t = kInf;
  const double lo[3] = {box.lo.x, box.lo.y, box.lo.z};
  const double hi[3] = {box.hi.x, box.hi.y, box.hi.z};
  const double o[3] = {p.x, p.y, p.z};
  const double d[3] = {way.x, way.y, way.z};
  for (int a = 0; a < 3; ++a) {
    if (o[a] < lo[a] || o[a] > hi[a]) return 0.0;
    if (d[a] > 0.0) t = std::min(t, (hi[a] - o[a]) / d[a]);
    if (d[a] < 0.0) t = std::min(t, (lo[a] - o[a]) / d[a]);
  }
  return t;
}

// The point of a body's surface next to p, and how far off the stated place may be. False: the
// field does not name one.
bool nearest(const Body& body, const Vec3& p, Vec3& on, double& slack) {
  const eval::Detail d = eval::evaluate(*body.program, p);
  if (!d.has_closest) return false;
  on = d.closest.mid();
  const Vec3 half = 0.5 * (Vec3{d.closest.x.hi(), d.closest.y.hi(), d.closest.z.hi()} -
                           Vec3{d.closest.x.lo(), d.closest.y.lo(), d.closest.z.lo()});
  slack = norm(half);
  return is_finite(on) && std::isfinite(slack);
}

}  // namespace

// ----------------------------------------------------------------------------------- clearance
Clearance clearance(const Body& a, const Body& b, const ClearanceOptions& options,
                    JobContext& job) {
  Clearance out;
  if (a.program == nullptr || b.program == nullptr || a.evaluator == nullptr ||
      b.evaluator == nullptr) {
    out.note = "two bodies are needed";
    return out;
  }
  const Box3& ba = a.program->bounds;
  const Box3& bb = b.program->bounds;
  const Vec3 lo{std::min(ba.lo.x, bb.lo.x), std::min(ba.lo.y, bb.lo.y), std::min(ba.lo.z, bb.lo.z)};
  const Vec3 hi{std::max(ba.hi.x, bb.hi.x), std::max(ba.hi.y, bb.hi.y), std::max(ba.hi.z, bb.hi.z)};
  const double side0 = std::max({hi.x - lo.x, hi.y - lo.y, hi.z - lo.z});
  if (!std::isfinite(side0) || !(side0 > 0.0) || !(options.tolerance > 0.0)) {
    out.note = "a body has no end, or the tolerance is not above 0";
    return out;
  }
  const double tol = options.tolerance;
  double upper = kInf;  // a certified distance between a point of a and a point of b
  double floor = kInf;  // every box given up holds no middle of a pair closer than this
  // Two points, one on each body, found by going to and fro between them from x.
  const auto polish = [&](const Vec3& x) {
    Vec3 pa;
    Vec3 pb;
    double sa = 0.0;
    double sb = 0.0;
    if (!nearest(a, x, pa, sa)) return;
    for (int step = 0; step < 40; ++step) {
      if (!nearest(b, pa, pb, sb)) return;
      Vec3 again;
      if (!nearest(a, pb, again, sa)) return;
      const bool still = norm(again - pa) <= 1e-13 * (1.0 + norm(pa));
      pa = again;
      const double far = norm(pa - pb) + sa + sb;
      if (far < upper) {
        upper = far;
        out.on_a = pa;
        out.on_b = pb;
      }
      if (still) break;
    }
  };

  std::vector<Vec3> boxes{0.5 * (lo + hi)};  // their middles: every box of a round is a cube
  double side = side0;
  std::vector<eval::Sample> sa;
  std::vector<eval::Sample> sb;
  std::vector<Vec3> kept;
  double least_kept = 0.0;
  bool stopped = false;
  for (int level = 0; level < 60 && !boxes.empty(); ++level) {
    if (job.cancelled()) {
      out.note = "cancelled";
      return out;
    }
    job.report("clearance", std::min(0.95, level / 40.0));
    ask(*a.evaluator, boxes, false, sa, out.asked);
    ask(*b.evaluator, boxes, false, sb, out.asked);
    const double r = 0.5 * std::sqrt(3.0) * side;
    // What the round's middles say: a point inside both, and the best pair so far.
    std::size_t best = boxes.size();
    double best_sum = kInf;
    for (std::size_t i = 0; i < boxes.size(); ++i) {
      const eval::Sample& x = sa[i];
      const eval::Sample& y = sb[i];
      const bool known = x.status != eval::Status::Unknown && y.status != eval::Status::Unknown;
      if (known && x.value < -x.error_bound && y.value < -y.error_bound) {
        out.relation = Relation::Cutting;
        out.inside_both = boxes[i];
        out.least = 0.0;
        out.most = 0.0;
        out.reached = true;
        return out;
      }
      if (x.status == eval::Status::Certified && y.status == eval::Status::Certified) {
        const double sum =
            std::max(x.value, 0.0) + x.error_bound + std::max(y.value, 0.0) + y.error_bound;
        if (sum < best_sum) {
          best_sum = sum;
          best = i;
        }
      }
    }
    if (best < boxes.size()) {
      upper = std::min(upper, best_sum);
      polish(boxes[best]);
    }
    kept.clear();
    least_kept = kInf;
    for (std::size_t i = 0; i < boxes.size(); ++i) {
      // The middle is at least this far from each body.
      const auto far = [](const eval::Sample& s) {
        return s.status != eval::Status::Unknown && s.value > s.error_bound
                   ? s.value - s.error_bound
                   : 0.0;
      };
      const double lower = 2.0 * (std::max(far(sa[i]), far(sb[i])) - r);
      if (lower >= upper - tol) {
        floor = std::min(floor, lower);
      } else {
        kept.push_back(boxes[i]);
        least_kept = std::min(least_kept, lower);
      }
    }
    if (kept.empty()) {
      boxes.clear();
      break;
    }
    if (kept.size() * 8 > options.most) {
      stopped = true;
      break;
    }
    side *= 0.5;
    boxes.clear();
    boxes.reserve(kept.size() * 8);
    for (const Vec3& c : kept) {
      for (int d = 0; d < 8; ++d) {
        boxes.push_back(c +
                        0.5 * side *
                            Vec3{(d & 1) ? 1.0 : -1.0, (d & 2) ? 1.0 : -1.0, (d & 4) ? 1.0 : -1.0});
      }
    }
  }
  if (!std::isfinite(upper)) {
    out.note = "the fields gave no certified distance";
    return out;
  }
  double least = std::min(floor, upper);
  if (stopped || !boxes.empty()) {
    least = std::min(least, least_kept);
    out.note = "stopped at the limit of boxes: the interval is as narrow as it got";
  }
  out.least = std::max(0.0, least);
  out.most = upper;
  out.relation = out.least > 0.0 ? Relation::Apart : Relation::Touching;
  out.reached = out.most - out.least <= tol;
  return out;
}

// ------------------------------------------------------------------------------ wall thickness
Wall wall_at(const Body& body, const Vec3& p, double farthest, double reach) {
  Wall out;
  if (body.program == nullptr || body.evaluator == nullptr || !(farthest > 0.0)) {
    out.why = "there is no body, or no distance to look within";
    return out;
  }
  const eval::Detail at = eval::evaluate(*body.program, p);
  if (at.sample.status == eval::Status::Unknown ||
      !(std::abs(at.sample.value) <= reach + at.sample.error_bound)) {
    out.why = "the point is not on the surface";
    return out;
  }
  const Vec3 n = unit(at.sample.gradient);
  if (!(norm(n) > 0.5)) {
    out.why = "the surface has no direction at the point";
    return out;
  }
  out.from = at.has_closest ? at.closest.mid() : p - at.sample.value * n;
  out.face = at.sample.patch;
  const double scale = size_of(*body.program);
  const double hit = 1e-9 * scale;
  const double start = 4.0 * hit;
  const Line line{out.from - start * n, -1.0 * n, farthest};
  std::vector<Stop> stops;
  std::uint64_t asked = 0;
  follow(body, std::span<const Line>(&line, 1), hit, true, stops, asked, null_job_context());
  const Stop& stop = stops[0];
  if (stop.first < 0.5 * start) {
    out.why = "the point is at an edge: the way in runs along another face";
    return out;
  }
  if (!stop.met) {
    out.why = "no other face within the distance looked at";
    return out;
  }
  if (stop.unsure) {
    out.why = "the field has no answer on the way through";
    return out;
  }
  // The line is now within `hit` of the far face. Step on until it is certainly out, then halve.
  double lo = stop.t;
  double hi = stop.t;
  eval::Sample last = stop.sample;
  double step = 2.0 * hit;
  bool out_of_it = false;
  for (int i = 0; i < 60 && !out_of_it; ++i) {
    hi = lo + step;
    const eval::Detail d = eval::evaluate(*body.program, line.origin + hi * line.way);
    if (d.sample.status != eval::Status::Unknown && d.sample.value > d.sample.error_bound) {
      out_of_it = true;
      last = d.sample;
    } else {
      step *= 2.0;
    }
  }
  if (!out_of_it) {
    out.why = "the far face was not passed";
    return out;
  }
  for (int i = 0; i < 80 && hi - lo > 1e-13 * scale; ++i) {
    const double mid = 0.5 * (lo + hi);
    const eval::Detail d = eval::evaluate(*body.program, line.origin + mid * line.way);
    if (d.sample.value > 0.0) {
      hi = mid;
      last = d.sample;
    } else {
      lo = mid;
    }
  }
  out.found = true;
  out.thickness = start + 0.5 * (lo + hi);
  out.bound =
      0.5 * (hi - lo) + at.sample.error_bound + last.error_bound + std::abs(at.sample.value);
  out.to = line.origin + (0.5 * (lo + hi)) * line.way;
  out.opposite = last.patch;
  return out;
}

Walls thin_walls(const Body& body, std::span<const view::Witness> points, double under,
                 JobContext& job) {
  Walls out;
  out.under = under;
  if (body.program == nullptr || body.evaluator == nullptr || !(under > 0.0)) {
    out.note = "there is no body, or no thickness to look under";
    return out;
  }
  const double hit = 1e-5 * under;
  const double start = 4.0 * hit;
  // A point of the cache may lie as far from the surface as the cache's tolerance, which is
  // more than a line may start below it. So every point is first put on the surface, and the
  // field says there which way is in.
  std::vector<Vec3> on(points.size());
  for (std::size_t i = 0; i < points.size(); ++i) on[i] = points[i].point;
  std::vector<eval::Sample> there;
  ask(*body.evaluator, on, true, there, out.asked);
  for (std::size_t i = 0; i < points.size(); ++i) {
    const eval::Sample& f = there[i];
    if (f.status == eval::Status::Unknown || !std::isfinite(f.value)) continue;
    if (norm(f.gradient) > 0.5) on[i] = on[i] - f.value * f.gradient;
  }
  ask(*body.evaluator, on, true, there, out.asked);
  std::vector<Line> lines;
  std::vector<std::size_t> which;
  lines.reserve(points.size());
  which.reserve(points.size());
  for (std::size_t i = 0; i < points.size(); ++i) {
    const eval::Sample& f = there[i];
    const Vec3 n = unit(f.gradient);
    if (f.status == eval::Status::Unknown || !(std::abs(f.value) <= hit) || !(norm(n) > 0.5)) {
      ++out.skipped;  // not on the surface, or no direction there
      continue;
    }
    lines.push_back({on[i] - start * n, -1.0 * n, under});
    which.push_back(i);
  }
  std::vector<Stop> stops;
  follow(body, lines, hit, true, stops, out.asked, job);
  if (job.cancelled()) {
    out.note = "cancelled";
    return out;
  }
  out.points = points.size();
  std::map<std::uint64_t, ThinWall> by_face;
  for (std::size_t q = 0; q < lines.size(); ++q) {
    const std::size_t i = which[q];
    const Stop& s = stops[q];
    // A line that starts nearer to another face than to its own runs along that face (the
    // point is at an edge), and one the field lost has no answer: neither is a wall.
    if (s.first < 0.5 * start || s.unsure) {
      ++out.skipped;
      continue;
    }
    if (!s.met) continue;
    // The far face is within `hit` of where the line stopped, so the way through is this long,
    // give or take what a slanted far face adds.
    const double thickness = start + s.t + std::max(0.0, -s.sample.value);
    if (!(thickness <= under)) continue;
    ThinWall& w = by_face[points[i].patch.bits];
    if (w.points == 0 || thickness < w.least) {
      w.face = points[i].patch;
      w.opposite = s.sample.patch;
      w.least = thickness;
      w.bound = 4.0 * hit + std::abs(there[i].value) + there[i].error_bound + s.sample.error_bound;
      w.at = on[i];
    }
    ++w.points;
  }
  for (const auto& [bits, w] : by_face) out.thin.push_back(w);
  std::sort(out.thin.begin(), out.thin.end(), [](const ThinWall& x, const ThinWall& y) {
    return x.least != y.least ? x.least < y.least : x.face.bits < y.face.bits;
  });
  return out;
}

// ---------------------------------------------------------------------- corners and the tool
namespace {

double degrees_between(const Vec3& a, const Vec3& b) {
  return std::atan2(norm(cross(a, b)), dot(a, b)) * 180.0 / std::numbers::pi;
}

bool no_normal(const eval::Sample& s) {
  return s.status == eval::Status::Unknown || !(norm(s.gradient) > 0.5);
}

// Two normals nearer than this, in degrees, show no edge between their places.
constexpr double kEdgeDegrees = 1.0;

enum class Edge { Real, Smooth, Unsure };

// Is the edge at a crease point a real one? Two places are taken, one on each side of it, and
// the stretch between them is halved, keeping the half the normal turns more in. Across a real
// edge the normal turns at one place, so the angle stays whole. Across a smooth join it turns
// evenly, so the angle halves each time. The stretch lies a quarter of its half length above
// the surface: there the field of two faces that meet in a hollow edge changes from one to the
// other on a plane, also where the field is a true distance. It is tried at ten lengths, from
// `reach` down, because the place may lie off the edge by any part of the spacing, and because
// something thin beside the edge hides it from a long stretch.
Edge edge_at(const Body& body, const mesh::CreasePoint& c, double reach, std::uint64_t& asked) {
  if (body.evaluator == nullptr) return Edge::Unsure;
  std::vector<eval::Sample> s;
  const Vec3 here[1] = {c.point};
  ask(*body.evaluator, here, true, s, asked);
  if (no_normal(s[0])) return Edge::Unsure;
  const Vec3 up = unit(s[0].gradient);
  Vec3 across = cross(c.along, up);
  if (!(norm(across) > 0.5)) return Edge::Unsure;
  across = unit(across);
  bool unsure = false;
  double h = reach;
  for (int length = 0; length < 10; ++length, h *= 0.25) {
    const Vec3 middle = c.point + (0.25 * h) * up;
    Vec3 ends[2] = {middle - h * across, middle + h * across};
    ask(*body.evaluator, ends, true, s, asked);
    if (no_normal(s[0]) || no_normal(s[1])) {
      unsure = true;
      continue;
    }
    Vec3 normals[2] = {unit(s[0].gradient), unit(s[1].gradient)};
    const double whole = degrees_between(normals[0], normals[1]);
    if (!(whole > kEdgeDegrees)) continue;
    double left = whole;
    for (int halving = 0; halving < 14; ++halving) {
      const Vec3 mid[1] = {0.5 * (ends[0] + ends[1])};
      ask(*body.evaluator, mid, true, s, asked);
      if (no_normal(s[0])) {
        left = -1.0;
        break;
      }
      const Vec3 n = unit(s[0].gradient);
      const double first = degrees_between(normals[0], n);
      const double second = degrees_between(n, normals[1]);
      const int moved = first >= second ? 1 : 0;  // the end of the half that is dropped
      ends[moved] = mid[0];
      normals[moved] = n;
      left = std::max(first, second);
    }
    if (left >= 0.5 * whole) return Edge::Real;
    if (left < 0.0 || left >= 0.01 * whole) unsure = true;
  }
  return unsure ? Edge::Unsure : Edge::Smooth;
}

}  // namespace

Corners corners(const Body& body, const mesh::Creases& creases,
                std::span<const view::Witness> points, double tool_radius, const Vec3& tool_way,
                double tilt) {
  Corners out;
  out.tool_radius = tool_radius;
  out.tool_way = unit(tool_way);
  if (body.program == nullptr || !(norm(out.tool_way) > 0.5)) return out;
  const Vec3& axis = out.tool_way;
  const double along_tool = std::cos(tilt * std::numbers::pi / 180.0);
  const double square_to_tool = std::sin(tilt * std::numbers::pi / 180.0);

  // Sharp ones: concave edges that run along the tool, where they are real edges. A pair of
  // faces is looked at place by place until one of its places shows a real edge.
  double reach = 0.0;
  for (const view::Witness& w : points) reach = std::max(reach, w.footprint);
  if (!(reach > 0.0)) reach = size_of(*body.program) / 100.0;
  struct Pair {
    Corner corner;
    bool real = false;
    bool unsure = false;
  };
  std::map<std::pair<std::uint64_t, std::uint64_t>, Pair> sharp;
  for (const mesh::CreasePoint& c : creases.points) {
    if (c.kind != mesh::CreaseKind::Concave) continue;
    if (std::abs(dot(c.along, axis)) < along_tool) continue;
    Pair& pair = sharp[{c.a.bits, c.b.bits}];
    Corner& k = pair.corner;
    if (k.points == 0) {
      k.sharp = true;
      k.radius = 0.0;
      k.a = c.a;
      k.b = c.b;
      k.fits = false;
    }
    ++k.points;
    if (pair.real) continue;
    const Edge edge = edge_at(body, c, reach, out.asked);
    if (edge == Edge::Real) {
      pair.real = true;
      k.at = c.point;
    } else if (edge == Edge::Unsure && !pair.unsure) {
      pair.unsure = true;
      k.at = c.point;
    }
  }
  for (const auto& [bits, pair] : sharp) {
    if (!pair.real && !pair.unsure) continue;  // every place of it is a smooth join
    Corner k = pair.corner;
    k.unsure = !pair.real;
    out.corners.push_back(k);
  }

  // Round ones: walls that stand along the tool and are hollow in the section square to it.
  // A few points of every face are enough to know its radius.
  std::map<std::uint64_t, std::vector<std::size_t>> of_face;
  for (std::size_t i = 0; i < points.size(); ++i) {
    if (std::abs(dot(unit(points[i].normal), axis)) > square_to_tool) continue;
    of_face[points[i].patch.bits].push_back(i);
  }
  constexpr std::size_t kSamples = 24;
  for (const auto& [bits, list] : of_face) {
    Corner k;
    const std::size_t stride = std::max<std::size_t>(1, list.size() / kSamples);
    for (std::size_t q = 0; q < list.size(); q += stride) {
      const view::Witness& w = points[list[q]];
      const query::Curvature c = query::curvature(*body.program, w.point);
      out.asked += c.evaluations;
      if (!c.found) continue;
      Vec3 level = cross(axis, c.normal);  // along the wall, square to the tool
      const double l = norm(level);
      if (!(l > 0.5)) continue;
      level = level / l;
      const double c1 = dot(level, c.d1);
      const double c2 = dot(level, c.d2);
      const double bend = c.k1 * c1 * c1 + c.k2 * c2 * c2;  // Euler: the curvature along `level`
      if (!(bend < -1e-9)) continue;                        // flat or bulging: no inside corner
      const double radius = -1.0 / bend;
      if (k.points == 0 || radius < k.radius) {
        k.radius = radius;
        k.at = c.point;
      }
      ++k.points;
    }
    if (k.points == 0) continue;
    k.sharp = false;
    k.a = PatchId::from_bits(bits);
    k.fits = k.radius >= tool_radius * (1.0 - 1e-9);
    out.corners.push_back(k);
  }
  std::sort(out.corners.begin(), out.corners.end(), [](const Corner& x, const Corner& y) {
    if (x.fits != y.fits) return !x.fits;
    if (x.radius != y.radius) return x.radius < y.radius;
    return x.a.bits != y.a.bits ? x.a.bits < y.a.bits : x.b.bits < y.b.bits;
  });
  for (const Corner& k : out.corners) out.refused += k.fits ? 0 : 1;
  return out;
}

// --------------------------------------------------------------------------------------- reach
namespace {

// Is the straight way from starts[q] to ends[q] free of the body? The end lies on a surface, so
// the way may meet one within two hits of its end. A way that is not free sets blocked[which[q]].
void free_ways(const Body& body, std::span<const Vec3> starts, std::span<const Vec3> ends,
               double hit, std::span<const std::size_t> which, std::vector<char>& blocked,
               std::uint64_t& asked, JobContext& job) {
  std::vector<Line> lines(starts.size());
  for (std::size_t q = 0; q < starts.size(); ++q) {
    const Vec3 to = ends[q] - starts[q];
    lines[q] = {starts[q], unit(to), norm(to)};
  }
  std::vector<Stop> stops;
  follow(body, lines, hit, false, stops, asked, job);
  for (std::size_t q = 0; q < starts.size(); ++q) {
    const Stop& s = stops[q];
    if (s.unsure || (s.met && s.t < lines[q].t_max - 2.0 * hit)) blocked[which[q]] = 1;
  }
}

}  // namespace

Reach reach(const Body& part, const Body& fixture, std::span<const view::Witness> points,
            const Vec3& way, const ReachOptions& options, JobContext& job) {
  Reach out;
  out.way = unit(way);
  if (part.program == nullptr || part.evaluator == nullptr || !(norm(out.way) > 0.5)) {
    out.note = "a part and a direction are needed";
    return out;
  }
  const bool held = fixture.program != nullptr && fixture.evaluator != nullptr;
  const double lift = options.lift > 0.0 ? options.lift : size_of(*part.program) / 500.0;
  out.lift = lift;
  // The directions: the axis, and the others evenly round a cone.
  std::vector<Vec3> ways{out.way};
  if (options.rays > 1 && options.cone > 0.0) {
    const Vec3 other = std::abs(out.way.x) < 0.6 ? Vec3{1.0, 0.0, 0.0} : Vec3{0.0, 1.0, 0.0};
    const Vec3 u = unit(cross(out.way, other));
    const Vec3 v = cross(out.way, u);
    const double open = options.cone * std::numbers::pi / 180.0;
    for (std::uint32_t i = 0; i + 1 < options.rays; ++i) {
      const double turn = 2.0 * std::numbers::pi * i / (options.rays - 1);
      ways.push_back(unit(std::cos(open) * out.way +
                          std::sin(open) * (std::cos(turn) * u + std::sin(turn) * v)));
    }
  }
  Box3 all = part.program->bounds;
  if (held) {
    const Box3& f = fixture.program->bounds;
    all.lo = {std::min(all.lo.x, f.lo.x), std::min(all.lo.y, f.lo.y), std::min(all.lo.z, f.lo.z)};
    all.hi = {std::max(all.hi.x, f.hi.x), std::max(all.hi.y, f.hi.y), std::max(all.hi.z, f.hi.z)};
  }
  if (!std::isfinite(norm(all.hi - all.lo))) {
    out.note = "a body has no end";
    return out;
  }
  all.lo = all.lo - Vec3{lift, lift, lift};
  all.hi = all.hi + Vec3{lift, lift, lift};

  const double hit = 0.25 * lift;
  // Where the lines of a point start: a lift's width in front of it. Where something else is
  // nearer to that place than the point's own face (the floor at the foot of a wall), the place
  // moves away from it as well, so that no line runs along a face it only touches. A place in
  // the material is no start, and the straight way from the start back to the point must be
  // free: otherwise a thin wall in front of the point would be stepped over.
  std::vector<Vec3> from(points.size());
  std::vector<char> blocked(points.size(), 0);
  for (std::size_t i = 0; i < points.size(); ++i) {
    from[i] = points[i].point + lift * unit(points[i].normal);
  }
  {
    std::vector<eval::Sample> there;
    ask(*part.evaluator, from, true, there, out.asked);
    std::vector<Vec3> starts;
    std::vector<Vec3> ends;
    std::vector<std::size_t> which;
    for (std::size_t i = 0; i < points.size(); ++i) {
      const eval::Sample& f = there[i];
      // A start on another face (a point at the very foot of a wall) is not in the material:
      // the field there is 0, give or take its rounding.
      if (f.status == eval::Status::Unknown || !(f.value >= -1e-9 * lift)) {
        blocked[i] = 1;
        continue;
      }
      if (f.value >= lift * (1.0 - 1e-6))
        continue;  // a free ball round the start touches the point
      if (norm(f.gradient) > 0.5) from[i] = from[i] + (lift - f.value) * f.gradient;
      starts.push_back(from[i]);
      ends.push_back(points[i].point);
      which.push_back(i);
    }
    free_ways(part, starts, ends, hit, which, blocked, out.asked, job);
    if (held && !job.cancelled()) {
      starts.clear();
      ends.clear();
      which.clear();
      for (std::size_t i = 0; i < points.size(); ++i) {
        if (blocked[i] != 0) continue;
        starts.push_back(from[i]);
        ends.push_back(points[i].point);
        which.push_back(i);
      }
      free_ways(fixture, starts, ends, hit, which, blocked, out.asked, job);
    }
  }
  std::vector<Line> lines;
  lines.reserve(points.size() * ways.size());
  for (std::size_t i = 0; i < points.size(); ++i) {
    // A blocked point keeps its lines, of no length, so that the lines stay in the points' order.
    for (const Vec3& d : ways) {
      lines.push_back({from[i], d, blocked[i] != 0 ? 0.0 : leaves(all, from[i], d)});
    }
  }
  out.rays = lines.size();
  std::vector<Stop> by_part;
  follow(part, lines, hit, false, by_part, out.asked, job);
  if (held && !job.cancelled()) {
    // Only the lines the part lets through are asked of the fixture.
    std::vector<Line> open;
    std::vector<std::size_t> which;
    for (std::size_t i = 0; i < lines.size(); ++i) {
      if (!by_part[i].met) {
        open.push_back(lines[i]);
        which.push_back(i);
      }
    }
    std::vector<Stop> stops;
    follow(fixture, open, hit, false, stops, out.asked, job);
    for (std::size_t q = 0; q < open.size(); ++q) {
      if (stops[q].met) by_part[which[q]].met = true;
    }
  }
  if (job.cancelled()) {
    out.note = "cancelled";
    return out;
  }
  std::map<std::uint64_t, FaceReach> by_face;
  for (std::size_t i = 0; i < points.size(); ++i) {
    FaceReach& f = by_face[points[i].patch.bits];
    f.face = points[i].patch;
    ++f.points;
    bool free = false;
    for (std::size_t d = 0; d < ways.size() && !free && blocked[i] == 0; ++d) {
      free = !by_part[i * ways.size() + d].met;
    }
    f.reached += free ? 1 : 0;
    f.undecided += blocked[i] != 0 ? 1 : 0;
    if (!free && !f.has_unreached) {
      f.has_unreached = true;
      f.first_unreached = points[i].point;
    }
    if (!free && blocked[i] == 0 && !f.has_stopped) {
      f.has_stopped = true;
      f.first_stopped = points[i].point;
    }
  }
  for (const auto& [bits, f] : by_face) {
    out.faces.push_back(f);
    out.unreached += f.reached == 0 ? 1 : 0;
  }
  return out;
}

}  // namespace fg::dfm
