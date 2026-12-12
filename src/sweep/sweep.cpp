// Sign convention: NEGATIVE inside.
#include "fieldgeom/sweep/sweep.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstring>
#include <limits>

#include "fieldgeom/core/sha256.h"

namespace fg::sweep {

namespace {

constexpr double kInf = std::numeric_limits<double>::infinity();
// How far to each side of a point taken to be on the surface the two checks are made that prove a
// point of the surface between them, in mm. A value with both ends is this much wider.
constexpr double kNudge = 1e-9;
// The deepest tree of boxes a walk can take: a walk keeps a list of the branches it has not
// been down yet, one for every level.
constexpr std::size_t kWalkDepth = 62;

bool zero(const Interval& a) { return a.lo() == 0.0 && a.hi() == 0.0; }

// a - b. Where the difference of the two numbers is itself a float64 number, it is that number
// and nothing wider: a move at one height then has a height of exactly 0, and is known to be
// level. The second line is the part of a - b that the first one rounded away.
Interval difference(double a, double b) {
  const double s = a - b;
  const double v = s - a;
  const double lost = (a - (s - v)) - (b + v);
  return (lost == 0.0 && std::isfinite(s)) ? Interval(s) : Interval(a) - Interval(b);
}

// A distance that every point of `p` certainly keeps from the box. 0 when they may touch.
double away(const Box3& b, const IVec3& p) {
  const Interval at[3] = {p.x, p.y, p.z};
  const double lo[3] = {b.lo.x, b.lo.y, b.lo.z};
  const double hi[3] = {b.hi.x, b.hi.y, b.hi.z};
  Interval sum(0.0);
  for (int i = 0; i < 3; ++i) {
    const double gap =
        std::max({0.0, (Interval(lo[i]) - at[i]).lo(), (at[i] - Interval(hi[i])).lo()});
    sum = sum + sqr(Interval(gap));
  }
  return std::max(0.0, sqrt(sum).lo());
}

// What a rounded box says at least: the signed distance to any convex thing that lies within
// `round` of the box is not below this, at any point of `p`.
//
// The rounded box is convex, and the signed distance to it is that to the box less `round`,
// everywhere. A convex thing in it is nowhere deeper and nowhere nearer than it. Outside the
// box the distance to the box is taken. In the box, or where the two cannot be told apart, how
// deep the point is in the box at most: the least way to a face, as a number below 0.
double away(const Box3& b, double round, const IVec3& p) {
  const double d = away(b, p);
  if (d > 0.0) {
    return (Interval(d) - Interval(round)).lo();
  }
  const Interval at[3] = {p.x, p.y, p.z};
  const double lo[3] = {b.lo.x, b.lo.y, b.lo.z};
  const double hi[3] = {b.hi.x, b.hi.y, b.hi.z};
  double deep = -kInf;
  for (int i = 0; i < 3; ++i) {
    deep = std::max({deep, (Interval(lo[i]) - at[i]).lo(), (at[i] - Interval(hi[i])).lo()});
  }
  return (Interval(deep) - Interval(round)).lo();
}

// The distance of the stage at q - t m.
Interval along_move(const Stage& s, const IVec3& q, const IVec3& m, const Interval& t) {
  const Interval x = q.x - t * m.x;
  const Interval y = q.y - t * m.y;
  return stage_distance(s, sqrt(sqr(x) + sqr(y)), q.z - t * m.z);
}

// A move across the axis (m.z is exactly 0): the distance of a stage never falls when the point
// moves away from the axis at one height, so the least over the move is the distance at the least
// distance from the axis. That one is the distance from a point to a segment, in closed form.
bool level(const IVec3& q, const IVec3& m, Interval& r, double& at) {
  at = 0.0;
  if (zero(m.x) && zero(m.y)) {
    r = sqrt(sqr(q.x) + sqr(q.y));
    return true;
  }
  const Interval len = sqrt(sqr(m.x) + sqr(m.y));
  if (!(len.lo() > 0.0)) {
    return false;
  }
  const Interval along = (q.x * m.x + q.y * m.y) / len;
  const Interval across = (q.x * m.y - q.y * m.x) / len;
  const Interval past = max(Interval(0.0), max(-along, along - len));
  r = sqrt(sqr(across) + sqr(past));
  at = std::clamp(along.mid() / len.mid(), 0.0, 1.0);
  return true;
}

// The method of the first milestone (docs/specs/PHASE_2_M1.md, C1).
class ChordMoveSweep final : public SweepMethod {
 public:
  Least eval(const Stage& stage, const IVec3& q, const IVec3& m) const override {
    Interval r;
    double at = 0.0;
    if (zero(m.z) && level(q, m, r, at)) {
      return {stage_distance(stage, r, q.z), at};
    }
    return sampled(stage, q, m);
  }

  Interval range(const Stage& stage, const IVec3& q, const IVec3& m) const override {
    Interval r;
    double at = 0.0;
    if (zero(m.z) && level(q, m, r, at)) {
      return stage_distance(stage, r, q.z);
    }
    // Below: the stage at every place of the move at once. Above: the stage at three places,
    // each of which is a place the tool does take.
    const double lo = along_move(stage, q, m, Interval(0.0, 1.0)).lo();
    double hi = kInf;
    for (const double t : {0.0, 0.5, 1.0}) {
      hi = std::min(hi, along_move(stage, q, m, Interval(t)).hi());
    }
    return {lo, hi};
  }

  DistanceClass distance_class() const override {
    return {DistanceKind::Exact, DistanceKind::LowerBound, 1.0, true};
  }

 private:
  struct Sample {
    double t = 0.0;
    Interval g;
  };
  static constexpr int kMost = 160;

  struct Samples {
    Sample at[kMost];
    int n = 0;
    // The sample at t, taken now if none is within `near` of it. Kept in the order of t. Two
    // samples a rounding apart would give a chord of any slope: the search below comes back to
    // the places it has been, and must find them.
    Interval add(const Stage& stage, const IVec3& q, const IVec3& m, double t, double near) {
      int i = 0;
      while (i < n && at[i].t < t) ++i;
      if (i < n && at[i].t - t <= near) return at[i].g;
      if (i > 0 && t - at[i - 1].t <= near) return at[i - 1].g;
      const Interval g = along_move(stage, q, m, Interval(t));
      if (n == kMost) return g;
      for (int k = n; k > i; --k) at[k] = at[k - 1];
      at[i] = {t, g};
      ++n;
      return g;
    }
  };

  // Any other straight move. The distance is a convex function g of t. Samples are taken where
  // the least must be: of two samples, the certainly greater one has the least on the other side
  // of it. Then, between two neighbouring samples, g is nowhere below the chord through the two
  // samples before them, continued, nor below the chord through the two after them. The least of
  // those bounds over every gap is a lower end, and the smallest sample an upper end. Both hold
  // whatever the samples were.
  static Least sampled(const Stage& stage, const IVec3& q, const IVec3& m) {
    Samples s;
    double a = 0.0;
    double b = 1.0;
    s.add(stage, q, m, a, 0.0);
    s.add(stage, q, m, b, 0.0);
    for (int round = 0; round < 44 && b - a > 1e-10; ++round) {
      const double x1 = a + 0.381966011250105 * (b - a);
      const double x2 = a + 0.618033988749895 * (b - a);
      if (!(a < x1 && x1 < x2 && x2 < b)) break;
      const double near = 0.02 * (b - a);
      const Interval g1 = s.add(stage, q, m, x1, near);
      const Interval g2 = s.add(stage, q, m, x2, near);
      if (g1.hi() < g2.lo()) {
        b = x2;
        continue;
      }
      if (g2.hi() < g1.lo()) {
        a = x1;
        continue;
      }
      const double xm = 0.5 * (x1 + x2);
      const Interval gm = s.add(stage, q, m, xm, near);
      if (gm.hi() < g1.lo() && gm.hi() < g2.lo()) {
        a = x1;
        b = x2;
      } else if (g1.hi() < gm.lo()) {
        b = xm;
      } else if (g2.hi() < gm.lo()) {
        a = xm;
      } else {
        break;  // flat between x1 and x2, as far as the numbers can tell
      }
    }
    Least out;
    double hi = kInf;
    for (int i = 0; i < s.n; ++i) {
      if (s.at[i].g.hi() < hi) {
        hi = s.at[i].g.hi();
        out.at = s.at[i].t;
      }
    }
    const Interval one(1.0);
    const Interval reach = sqrt(sqr(m.x) + sqr(m.y) + sqr(m.z));
    double lo = kInf;
    for (int i = 0; i + 1 < s.n; ++i) {
      const Interval ga = s.at[i].g;
      const Interval gb = s.at[i + 1].g;
      const Interval w = Interval(s.at[i + 1].t) - Interval(s.at[i].t);
      const bool left = i >= 1;
      const bool right = i + 2 < s.n;
      Interval before;  // the slope of the chord before the gap
      Interval after;   // the slope of the chord after it
      if (left) {
        before = (ga - s.at[i - 1].g) / (Interval(s.at[i].t) - Interval(s.at[i - 1].t));
      }
      if (right) {
        after = (s.at[i + 2].g - gb) / (Interval(s.at[i + 2].t) - Interval(s.at[i + 1].t));
      }
      double piece = 0.0;
      if (left && right) {
        // Both chords bound g in the gap. So does any mean of the two, which is a line, and a
        // line is least at an end of the gap. The weights are chosen to make it flat.
        const double steep = after.mid() - before.mid();
        const double share = steep > 0.0 ? std::clamp(after.mid() / steep, 0.0, 1.0) : 0.5;
        const Interval wa(share);
        const Interval wb = one - wa;
        piece = min(wa * ga + wb * (gb - after * w), wa * (ga + before * w) + wb * gb).lo();
      } else if (left) {
        piece = min(ga, ga + before * w).lo();
      } else if (right) {
        piece = min(gb - after * w, gb).lo();
      } else {
        // Two samples only: the distance changes by at most the length of the move.
        piece = (min(ga, gb) - reach * w).lo();
      }
      lo = std::min(lo, piece);
    }
    out.value = Interval(std::min(lo, hi), hi);
    return out;
  }
};

// The plane that the stage lies behind at every place of the move, with the normal n, as a line
// in t: at the place t no point of `q` is nearer to the stage than `at0 - t * fall`. From the
// support of the stage (profile.h): the distance at x is at least (n . x - support(n)) / |n|, and
// x = q - t m.
struct Behind {
  Interval at0;
  Interval fall;
  bool ok = false;
};
Behind behind(const Stage& stage, const IVec3& q, const IVec3& m, const Vec3& n) {
  Behind out;
  const Interval nx(n.x);
  const Interval ny(n.y);
  const Interval nz(n.z);
  const Interval across = sqrt(sqr(nx) + sqr(ny));
  const Interval len = sqrt(sqr(nx) + sqr(ny) + sqr(nz));
  if (!(len.lo() > 0.0) || !std::isfinite(len.hi())) {
    return out;
  }
  out.at0 = (nx * q.x + ny * q.y + nz * q.z - stage_support(stage, across, nz)) / len;
  out.fall = (nx * m.x + ny * m.y + nz * m.z) / len;
  out.ok = true;
  return out;
}

class LinearMoveSweep final : public SweepMethod {
 public:
  Least eval(const Stage& stage, const IVec3& q, const IVec3& m) const override {
    Interval r;
    double at = 0.0;
    if (zero(m.z) && level(q, m, r, at)) {
      return {stage_distance(stage, r, q.z), at};
    }
    return planes(stage, q, m);
  }

  // The same enclosure holds for a box of points: the plane is behind the stage for every one of
  // them, and the place the upper end is taken at is a place of the move for every one of them.
  Interval range(const Stage& stage, const IVec3& q, const IVec3& m) const override {
    return eval(stage, q, m).value;
  }

  DistanceClass distance_class() const override {
    return {DistanceKind::Exact, DistanceKind::LowerBound, 1.0, true};
  }

 private:
  // Any other straight move. The distance g(t) of the stage at q - t m is convex in t, and its
  // slope is -(n . m), n being the way in which the distance grows there. Plain numbers at the
  // middle of q and m find where the slope changes its sign. That is only a guide. The bounds are
  // made after it, with intervals:
  //   above   g at the place found, a place the tool does take;
  //   below   the plane behind the stage with the normal found there (`behind`). Where the least
  //           is between the ends, two planes, one from each side of it, are weighted so that
  //           their mean does not fall along the move. A mean of two lower bounds is one.
  static Least planes(const Stage& stage, const IVec3& q, const IVec3& m) {
    const Vec3 q0 = q.mid();
    const Vec3 m0 = m.mid();
    const auto normal = [&](double t) {
      const Vec3 x = q0 - t * m0;
      const double r = hypot2(x.x, x.y);
      const Slope s = stage_slope(stage, r, x.z);
      return r > 0.0 ? Vec3{s.r * x.x / r, s.r * x.y / r, s.z} : Vec3{s.r, 0.0, s.z};
    };
    double a = 0.0;
    double b = 1.0;
    Vec3 na = normal(a);
    Vec3 nb = normal(b);
    double fa = dot(na, m0);  // above 0: the distance falls as t grows
    double fb = dot(nb, m0);
    double weight = 1.0;  // of the plane at a
    if (!(fa > 0.0)) {
      b = a;  // rising from the start: the least is at the start
      nb = na;
    } else if (!(fb < 0.0)) {
      a = b;  // still falling at the end: the least is at the end
      na = nb;
    } else {
      for (int round = 0; round < 64; ++round) {
        const double mid = 0.5 * (a + b);
        if (!(a < mid && mid < b)) break;
        const Vec3 n = normal(mid);
        const double f = dot(n, m0);
        if (f > 0.0) {
          a = mid;
          na = n;
          fa = f;
        } else if (f < 0.0) {
          b = mid;
          nb = n;
          fb = f;
        } else {
          a = b = mid;
          na = nb = n;
          break;
        }
      }
      if (a < b) {
        weight = std::clamp(-fb / (fa - fb), 0.0, 1.0);
      }
    }
    Least out;
    const Interval ga = along_move(stage, q, m, Interval(a));
    double hi = ga.hi();
    out.at = a;
    if (a < b) {
      const Interval gb = along_move(stage, q, m, Interval(b));
      if (gb.hi() < hi) {
        hi = gb.hi();
        out.at = b;
      }
    }
    // Below. Without a usable normal: the stage at every place of the move at once.
    const Interval zero_(0.0);
    const Behind pa = behind(stage, q, m, na);
    double lo = -kInf;
    if (a < b) {
      const Behind pb = behind(stage, q, m, nb);
      if (pa.ok && pb.ok) {
        const Interval wa(weight);
        const Interval wb = Interval(1.0) - wa;
        lo = (wa * pa.at0 + wb * pb.at0 - max(zero_, wa * pa.fall + wb * pb.fall)).lo();
      }
    } else if (pa.ok) {
      // One place: the line at0 - t * fall is least at an end of the move.
      lo = (pa.at0 - max(zero_, pa.fall)).lo();
    }
    if (!(lo > -kInf)) {
      lo = along_move(stage, q, m, Interval(0.0, 1.0)).lo();
    }
    out.value = Interval(std::min(lo, hi), hi);
    return out;
  }
};

void feed(Sha256& h, double x) {
  std::uint8_t bytes[8];
  std::memcpy(bytes, &x, 8);
  h.update(bytes);
}
void feed(Sha256& h, const Interval& a) {
  feed(h, a.lo());
  feed(h, a.hi());
}

bool finite(const Vec3& v) {
  return std::isfinite(v.x) && std::isfinite(v.y) && std::isfinite(v.z);
}

}  // namespace

const SweepMethod& linear_move_sweep() {
  static const LinearMoveSweep method;
  return method;
}

const SweepMethod& chord_move_sweep() {
  static const ChordMoveSweep method;
  return method;
}

std::shared_ptr<const Swept> Swept::make(Profile tool, std::vector<Move> moves, std::string* why) {
  const auto refuse = [&](std::string what) {
    if (why != nullptr) *why = std::move(what);
    return std::shared_ptr<const Swept>();
  };
  if (std::string problem = problem_of(tool); !problem.empty()) {
    return refuse(std::move(problem));
  }
  if (moves.empty()) {
    return refuse("there is no move");
  }
  for (std::size_t i = 0; i < moves.size(); ++i) {
    if (!finite(moves[i].from) || !finite(moves[i].to)) {
      return refuse("move " + std::to_string(i) + ": one of its ends is not finite");
    }
  }
  std::shared_ptr<Swept> out(new Swept());
  out->tool_ = std::move(tool);
  out->moves_ = std::move(moves);
  const std::size_t stages = out->tool_.stages.size();
  if (out->moves_.size() > (std::size_t{1} << 31) / stages) {
    return refuse("there are more moves and stages than the index can number");
  }
  Sha256 h;
  for (const Stage& s : out->tool_.stages) {
    feed(h, s.radius);
    feed(h, s.corner);
    feed(h, s.bottom);
    feed(h, s.top);
    feed(h, static_cast<double>(static_cast<std::uint8_t>(s.role)));
  }
  // An entry for every stage on every move, with the rounded box of what that stage sweeps
  // there: the box of the core of the stage along the move, and the corner radius around it.
  // A stage is its core and every point within the corner radius of it, cut off at the top, so
  // it lies in that. For a tool whose numbers are ranges the largest core and the largest
  // corner are taken, which hold every tool the numbers allow.
  std::vector<Entry> entries;
  std::vector<Box3> boxes;
  std::vector<double> rounds;
  rounds.reserve(out->moves_.size() * stages);
  entries.reserve(out->moves_.size() * stages);
  boxes.reserve(out->moves_.size() * stages);
  out->spans_.reserve(out->moves_.size());
  for (std::size_t i = 0; i < out->moves_.size(); ++i) {
    const Move& mv = out->moves_[i];
    const IVec3 path = hull(IVec3(mv.from), IVec3(mv.to));
    for (std::size_t k = 0; k < stages; ++k) {
      const Stage& s = out->tool_.stages[k];
      const Interval side(-s.radius.hi(), s.radius.hi());
      const Interval height(s.bottom.lo(), s.top.hi());
      const Box3 box = IVec3(path.x + side, path.y + side, path.z + height).box();
      const double core = std::max(0.0, (s.radius - s.corner).hi());
      const Interval core_side(-core, core);
      const Interval core_height((s.bottom + s.corner).lo(), s.top.hi());
      entries.push_back({static_cast<std::uint32_t>(i), static_cast<std::uint32_t>(k)});
      boxes.push_back(IVec3(path.x + core_side, path.y + core_side, path.z + core_height).box());
      rounds.push_back(s.corner.hi());
      out->bounds_ = boxes.size() == 1 ? box : hull(out->bounds_, box);
    }
    out->spans_.push_back({difference(mv.to.x, mv.from.x), difference(mv.to.y, mv.from.y),
                           difference(mv.to.z, mv.from.z)});
    for (const double x : {mv.from.x, mv.from.y, mv.from.z, mv.to.x, mv.to.y, mv.to.z}) {
      feed(h, x);
    }
  }
  out->id_ = h.finish();
  out->index_ = make_box_tree(entries, boxes, rounds);
  if (out->index_ == nullptr || out->index_->stats().depth > kWalkDepth) {
    return refuse("the index of the moves could not be built");
  }
  return out;
}

std::shared_ptr<const Swept> Swept::first(std::size_t count) const {
  if (count == 0 || count > moves_.size()) {
    return nullptr;
  }
  return make(tool_, std::vector<Move>(moves_.begin(), moves_.begin() + static_cast<long>(count)));
}

std::shared_ptr<const Swept> Swept::asking_every_move() const {
  std::shared_ptr<Swept> out(new Swept(*this));
  out->cull_ = false;
  return out;
}

Swept::Plain Swept::plain(const IVec3& p, bool cull, Asked* count) const {
  const SweepMethod& method = linear_move_sweep();
  const std::span<const IndexNode> nodes = index_->nodes();
  const std::span<const Entry> entries = index_->entries();
  const std::span<const Box3> boxes = index_->boxes();
  const std::span<const double> rounds = index_->rounds();
  Plain best;
  best.value = Interval(kInf, kInf);
  // One entry, a stage on a move. `near` is what its rounded box says at least. The stage is
  // convex and lies in the rounded box at every place of the move, so its distance is not
  // below `near`, inside or outside.
  const auto ask = [&](const Entry& e, double near) {
    const IVec3 q = p - IVec3(moves_[e.move].from);
    const Least g = method.eval(tool_.stages[e.stage], q, spans_[e.move]);
    const double lo = std::max(g.value.lo(), near);
    const double hi = std::max(lo, g.value.hi());
    // Of two with the same upper end the lower move, then the lower stage: whatever the order
    // they were asked in.
    if (hi < best.value.hi() ||
        (hi == best.value.hi() &&
         (e.move < best.move || (e.move == best.move && e.stage < best.stage)))) {
      best.move = e.move;
      best.stage = e.stage;
      best.at = g.at;
    }
    best.value = Interval(std::min(best.value.lo(), lo), std::min(best.value.hi(), hi));
    if (count != nullptr) {
      ++count->entries;
      if (count->which != nullptr) count->which->push_back(e);
    }
  };
  if (!cull) {
    for (std::size_t i = 0; i < entries.size(); ++i) {
      ask(entries[i], away(boxes[i], rounds[i], p));
    }
    return best;
  }
  struct Item {
    std::uint32_t node;
    double near;
  };
  std::array<Item, kWalkDepth + 2> stack;
  std::size_t top = 0;
  stack[top++] = {0U, away(nodes[0].box, nodes[0].round, p)};
  if (count != nullptr) ++count->boxes;
  while (top > 0) {
    const Item it = stack[--top];
    if (it.near > best.value.hi()) {
      continue;
    }
    const IndexNode& n = nodes[it.node];
    if (n.count > 0) {
      for (std::uint32_t i = n.first; i < n.first + n.count; ++i) {
        const double near = away(boxes[i], rounds[i], p);
        if (count != nullptr) ++count->boxes;
        if (near > best.value.hi()) {
          continue;
        }
        ask(entries[i], near);
      }
      continue;
    }
    const std::uint32_t one = it.node + 1;
    const std::uint32_t two = n.second;
    const double near_one = away(nodes[one].box, nodes[one].round, p);
    const double near_two = away(nodes[two].box, nodes[two].round, p);
    if (count != nullptr) count->boxes += 2;
    // The nearer branch is walked first: it is put on last.
    if (near_one <= near_two) {
      stack[top++] = {two, near_two};
      stack[top++] = {one, near_one};
    } else {
      stack[top++] = {one, near_one};
      stack[top++] = {two, near_two};
    }
  }
  return best;
}

Asked Swept::asked(const Vec3& p, std::vector<Entry>* which) const {
  Asked count;
  count.which = which;
  plain(IVec3(p), true, &count);
  return count;
}

std::size_t Swept::first_move_in(const IVec3& box) const {
  const std::span<const IndexNode> nodes = index_->nodes();
  const std::span<const Entry> entries = index_->entries();
  const std::span<const Box3> boxes = index_->boxes();
  const std::span<const double> rounds = index_->rounds();
  std::size_t first = moves_.size();
  std::array<std::uint32_t, kWalkDepth + 2> stack;
  std::size_t top = 0;
  stack[top++] = 0U;
  while (top > 0) {
    const std::uint32_t at = stack[--top];
    const IndexNode& n = nodes[at];
    if (n.earliest >= first || away(n.box, n.round, box) > 0.0) {
      continue;
    }
    if (n.count > 0) {
      for (std::uint32_t i = n.first; i < n.first + n.count; ++i) {
        if (entries[i].move < first && !(away(boxes[i], rounds[i], box) > 0.0)) {
          first = entries[i].move;
        }
      }
      continue;
    }
    stack[top++] = n.second;
    stack[top++] = at + 1;
  }
  return first;
}

SweptSample Swept::sample(const Vec3& p, bool cull) const {
  const Plain f = plain(IVec3(p), cull);
  SweptSample out;
  out.value = f.value;
  out.move = f.move;
  out.stage = f.stage;
  const Move& mv = moves_[f.move];
  const Vec3 q = p - mv.from - f.at * (mv.to - mv.from);
  const double r = hypot2(q.x, q.y);
  const Slope s = stage_slope(tool_.stages[f.stage], r, q.z);
  const Vec3 n = r > 0.0 ? Vec3{s.r * q.x / r, s.r * q.y / r, s.z} : Vec3{s.r, 0.0, s.z};
  out.gradient = n;
  out.upper_ok = true;
  out.lower_ok = f.value.lo() > 0.0;
  if (out.lower_ok) {
    return out;  // outside: the least distance is the distance
  }
  // Inside, or on the surface. The value says how deep the point is in the tool at one place.
  // The swept solid may be deeper. It is not when a point of its surface is that near: one
  // point certainly inside and one certainly outside, a nudge apart, have such a point between
  // them.
  const double step = kNudge + 8.0 * (f.value.hi() - f.value.lo());
  if (!std::isfinite(step)) {
    return out;
  }
  const Vec3 on = p - f.value.mid() * n;
  const Vec3 in = on - step * n;
  const Vec3 beyond = on + step * n;
  if (plain(IVec3(in), cull).value.hi() < 0.0 && plain(IVec3(beyond), cull).value.lo() > 0.0) {
    out.has_closest = true;
    out.closest = hull(IVec3(in), IVec3(beyond));
    const double reach =
        std::max(norm(IVec3(p) - IVec3(in)).hi(), norm(IVec3(p) - IVec3(beyond)).hi());
    out.value = Interval(-reach, std::max(-reach, f.value.hi()));
    out.lower_ok = true;
  }
  return out;
}

SweptRange Swept::over(const IVec3& box, bool cull) const {
  SweptRange out;
  out.value = plain(box, cull).value;
  // The value at the middle, give or take the way to the farthest point of the box: the field
  // changes by at most 1 per mm.
  const double reach = rad(box);
  if (std::isfinite(reach)) {
    const Interval around = plain(IVec3(box.mid()), cull).value + Interval(-reach, reach);
    out.value = Interval(
        std::max(out.value.lo(), around.lo()),
        std::max(std::max(out.value.lo(), around.lo()), std::min(out.value.hi(), around.hi())));
  }
  out.upper_ok = true;
  out.lower_ok = out.value.lo() > 0.0;
  return out;
}

}  // namespace fg::sweep
