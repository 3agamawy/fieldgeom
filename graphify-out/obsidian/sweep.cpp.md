---
source_file: "src/sweep/sweep.cpp"
type: "code"
community: "Community 40"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_40
---

# sweep.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/sweep/sweep.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/sweep/sweep.cpp) · 403 lines

Recent commits:

- 2026-12-11 · `203cdb1b1` · Phase 2, first milestone: the first cut, stock states, frames, and limits of memory and time

Opening comment:

```cpp
// Sign convention: NEGATIVE inside.
```

> [!abstract]- Full source (403 lines)
> ```cpp
> // Sign convention: NEGATIVE inside.
> #include "fieldgeom/sweep/sweep.h"
>
> #include <algorithm>
> #include <cmath>
> #include <cstring>
> #include <limits>
>
> #include "fieldgeom/core/sha256.h"
>
> namespace fg::sweep {
>
> namespace {
>
> constexpr double kInf = std::numeric_limits<double>::infinity();
> // How far to each side of a point taken to be on the surface the two checks are made that prove a
> // point of the surface between them, in mm. A value with both ends is this much wider.
> constexpr double kNudge = 1e-9;
>
> bool zero(const Interval& a) { return a.lo() == 0.0 && a.hi() == 0.0; }
>
> // a - b. Where the difference of the two numbers is itself a float64 number, it is that number
> // and nothing wider: a move at one height then has a height of exactly 0, and is known to be
> // level. The second line is the part of a - b that the first one rounded away.
> Interval difference(double a, double b) {
>   const double s = a - b;
>   const double v = s - a;
>   const double lost = (a - (s - v)) - (b + v);
>   return (lost == 0.0 && std::isfinite(s)) ? Interval(s) : Interval(a) - Interval(b);
> }
>
> // A distance that every point of `p` certainly keeps from the box. 0 when they may touch.
> double away(const Box3& b, const IVec3& p) {
>   const Interval at[3] = {p.x, p.y, p.z};
>   const double lo[3] = {b.lo.x, b.lo.y, b.lo.z};
>   const double hi[3] = {b.hi.x, b.hi.y, b.hi.z};
>   Interval sum(0.0);
>   for (int i = 0; i < 3; ++i) {
>     const double gap =
>         std::max({0.0, (Interval(lo[i]) - at[i]).lo(), (at[i] - Interval(hi[i])).lo()});
>     sum = sum + sqr(Interval(gap));
>   }
>   return std::max(0.0, sqrt(sum).lo());
> }
>
> // The distance of the stage at q - t m.
> Interval along_move(const Stage& s, const IVec3& q, const IVec3& m, const Interval& t) {
>   const Interval x = q.x - t * m.x;
>   const Interval y = q.y - t * m.y;
>   return stage_distance(s, sqrt(sqr(x) + sqr(y)), q.z - t * m.z);
> }
>
> // A move across the axis (m.z is exactly 0): the distance of a stage never falls when the point
> // moves away from the axis at one height, so the least over the move is the distance at the least
> // distance from the axis. That one is the distance from a point to a segment, in closed form.
> bool level(const IVec3& q, const IVec3& m, Interval& r, double& at) {
>   at = 0.0;
>   if (zero(m.x) && zero(m.y)) {
>     r = sqrt(sqr(q.x) + sqr(q.y));
>     return true;
>   }
>   const Interval len = sqrt(sqr(m.x) + sqr(m.y));
>   if (!(len.lo() > 0.0)) {
>     return false;
>   }
>   const Interval along = (q.x * m.x + q.y * m.y) / len;
>   const Interval across = (q.x * m.y - q.y * m.x) / len;
>   const Interval past = max(Interval(0.0), max(-along, along - len));
>   r = sqrt(sqr(across) + sqr(past));
>   at = std::clamp(along.mid() / len.mid(), 0.0, 1.0);
>   return true;
> }
>
> class LinearMoveSweep final : public SweepMethod {
>  public:
>   Least eval(const Stage& stage, const IVec3& q, const IVec3& m) const override {
>     Interval r;
>     double at = 0.0;
>     if (zero(m.z) && level(q, m, r, at)) {
>       return {stage_distance(stage, r, q.z), at};
>     }
>     return sampled(stage, q, m);
>   }
>
>   Interval range(const Stage& stage, const IVec3& q, const IVec3& m) const override {
>     Interval r;
>     double at = 0.0;
>     if (zero(m.z) && level(q, m, r, at)) {
>       return stage_distance(stage, r, q.z);
>     }
>     // Below: the stage at every place of the move at once. Above: the stage at three places,
>     // each of which is a place the tool does take.
>     const double lo = along_move(stage, q, m, Interval(0.0, 1.0)).lo();
>     double hi = kInf;
>     for (const double t : {0.0, 0.5, 1.0}) {
>       hi = std::min(hi, along_move(stage, q, m, Interval(t)).hi());
>     }
>     return {lo, hi};
>   }
>
>   DistanceClass distance_class() const override {
>     return {DistanceKind::Exact, DistanceKind::LowerBound, 1.0, true};
>   }
>
>  private:
>   struct Sample {
>     double t = 0.0;
>     Interval g;
>   };
>   static constexpr int kMost = 160;
>
>   struct Samples {
>     Sample at[kMost];
>     int n = 0;
>     // The sample at t, taken now if none is within `near` of it. Kept in the order of t. Two
>     // samples a rounding apart would give a chord of any slope: the search below comes back to
>     // the places it has been, and must find them.
>     Interval add(const Stage& stage, const IVec3& q, const IVec3& m, double t, double near) {
>       int i = 0;
>       while (i < n && at[i].t < t) ++i;
>       if (i < n && at[i].t - t <= near) return at[i].g;
>       if (i > 0 && t - at[i - 1].t <= near) return at[i - 1].g;
>       const Interval g = along_move(stage, q, m, Interval(t));
>       if (n == kMost) return g;
>       for (int k = n; k > i; --k) at[k] = at[k - 1];
>       at[i] = {t, g};
>       ++n;
>       return g;
>     }
>   };
>
>   // Any other straight move. The distance is a convex function g of t. Samples are taken where
>   // the least must be: of two samples, the certainly greater one has the least on the other side
>   // of it. Then, between two neighbouring samples, g is nowhere below the chord through the two
>   // samples before them, continued, nor below the chord through the two after them. The least of
>   // those bounds over every gap is a lower end, and the smallest sample an upper end. Both hold
>   // whatever the samples were.
>   static Least sampled(const Stage& stage, const IVec3& q, const IVec3& m) {
>     Samples s;
>     double a = 0.0;
>     double b = 1.0;
>     s.add(stage, q, m, a, 0.0);
>     s.add(stage, q, m, b, 0.0);
>     for (int round = 0; round < 44 && b - a > 1e-10; ++round) {
>       const double x1 = a + 0.381966011250105 * (b - a);
>       const double x2 = a + 0.618033988749895 * (b - a);
>       if (!(a < x1 && x1 < x2 && x2 < b)) break;
>       const double near = 0.02 * (b - a);
>       const Interval g1 = s.add(stage, q, m, x1, near);
>       const Interval g2 = s.add(stage, q, m, x2, near);
>       if (g1.hi() < g2.lo()) {
>         b = x2;
>         continue;
>       }
>       if (g2.hi() < g1.lo()) {
>         a = x1;
>         continue;
>       }
>       const double xm = 0.5 * (x1 + x2);
>       const Interval gm = s.add(stage, q, m, xm, near);
>       if (gm.hi() < g1.lo() && gm.hi() < g2.lo()) {
>         a = x1;
>         b = x2;
>       } else if (g1.hi() < gm.lo()) {
>         b = xm;
>       } else if (g2.hi() < gm.lo()) {
>         a = xm;
>       } else {
>         break;  // flat between x1 and x2, as far as the numbers can tell
>       }
>     }
>     Least out;
>     double hi = kInf;
>     for (int i = 0; i < s.n; ++i) {
>       if (s.at[i].g.hi() < hi) {
>         hi = s.at[i].g.hi();
>         out.at = s.at[i].t;
>       }
>     }
>     const Interval one(1.0);
>     const Interval reach = sqrt(sqr(m.x) + sqr(m.y) + sqr(m.z));
>     double lo = kInf;
>     for (int i = 0; i + 1 < s.n; ++i) {
>       const Interval ga = s.at[i].g;
>       const Interval gb = s.at[i + 1].g;
>       const Interval w = Interval(s.at[i + 1].t) - Interval(s.at[i].t);
>       const bool left = i >= 1;
>       const bool right = i + 2 < s.n;
>       Interval before;  // the slope of the chord before the gap
>       Interval after;   // the slope of the chord after it
>       if (left) {
>         before = (ga - s.at[i - 1].g) / (Interval(s.at[i].t) - Interval(s.at[i - 1].t));
>       }
>       if (right) {
>         after = (s.at[i + 2].g - gb) / (Interval(s.at[i + 2].t) - Interval(s.at[i + 1].t));
>       }
>       double piece = 0.0;
>       if (left && right) {
>         // Both chords bound g in the gap. So does any mean of the two, which is a line, and a
>         // line is least at an end of the gap. The weights are chosen to make it flat.
>         const double steep = after.mid() - before.mid();
>         const double share = steep > 0.0 ? std::clamp(after.mid() / steep, 0.0, 1.0) : 0.5;
>         const Interval wa(share);
>         const Interval wb = one - wa;
>         piece = min(wa * ga + wb * (gb - after * w), wa * (ga + before * w) + wb * gb).lo();
>       } else if (left) {
>         piece = min(ga, ga + before * w).lo();
>       } else if (right) {
>         piece = min(gb - after * w, gb).lo();
>       } else {
>         // Two samples only: the distance changes by at most the length of the move.
>         piece = (min(ga, gb) - reach * w).lo();
>       }
>       lo = std::min(lo, piece);
>     }
>     out.value = Interval(std::min(lo, hi), hi);
>     return out;
>   }
> };
>
> void feed(Sha256& h, double x) {
>   std::uint8_t bytes[8];
>   std::memcpy(bytes, &x, 8);
>   h.update(bytes);
> }
> void feed(Sha256& h, const Interval& a) {
>   feed(h, a.lo());
>   feed(h, a.hi());
> }
>
> bool finite(const Vec3& v) {
>   return std::isfinite(v.x) && std::isfinite(v.y) && std::isfinite(v.z);
> }
>
> }  // namespace
>
> const SweepMethod& linear_move_sweep() {
>   static const LinearMoveSweep method;
>   return method;
> }
>
> std::shared_ptr<const Swept> Swept::make(Profile tool, std::vector<Move> moves, std::string* why) {
>   const auto refuse = [&](std::string what) {
>     if (why != nullptr) *why = std::move(what);
>     return std::shared_ptr<const Swept>();
>   };
>   if (std::string problem = problem_of(tool); !problem.empty()) {
>     return refuse(std::move(problem));
>   }
>   if (moves.empty()) {
>     return refuse("there is no move");
>   }
>   for (std::size_t i = 0; i < moves.size(); ++i) {
>     if (!finite(moves[i].from) || !finite(moves[i].to)) {
>       return refuse("move " + std::to_string(i) + ": one of its ends is not finite");
>     }
>   }
>   std::shared_ptr<Swept> out(new Swept());
>   out->tool_ = std::move(tool);
>   out->moves_ = std::move(moves);
>   const Extent e = extent_of(out->tool_);
>   const Interval side(-e.radius, e.radius);
>   const Interval height(e.bottom, e.top);
>   Sha256 h;
>   for (const Stage& s : out->tool_.stages) {
>     feed(h, s.radius);
>     feed(h, s.corner);
>     feed(h, s.bottom);
>     feed(h, s.top);
>     feed(h, static_cast<double>(static_cast<std::uint8_t>(s.role)));
>   }
>   out->boxes_.reserve(out->moves_.size());
>   out->spans_.reserve(out->moves_.size());
>   for (std::size_t i = 0; i < out->moves_.size(); ++i) {
>     const Move& mv = out->moves_[i];
>     const IVec3 path = hull(IVec3(mv.from), IVec3(mv.to));
>     const Box3 box = IVec3(path.x + side, path.y + side, path.z + height).box();
>     out->boxes_.push_back(box);
>     out->spans_.push_back({difference(mv.to.x, mv.from.x), difference(mv.to.y, mv.from.y),
>                            difference(mv.to.z, mv.from.z)});
>     out->bounds_ = i == 0 ? box : hull(out->bounds_, box);
>     for (const double x : {mv.from.x, mv.from.y, mv.from.z, mv.to.x, mv.to.y, mv.to.z}) {
>       feed(h, x);
>     }
>   }
>   out->id_ = h.finish();
>   return out;
> }
>
> std::shared_ptr<const Swept> Swept::first(std::size_t count) const {
>   if (count == 0 || count > moves_.size()) {
>     return nullptr;
>   }
>   return make(tool_, std::vector<Move>(moves_.begin(), moves_.begin() + static_cast<long>(count)));
> }
>
> std::shared_ptr<const Swept> Swept::asking_every_move() const {
>   std::shared_ptr<Swept> out(new Swept(*this));
>   out->cull_ = false;
>   return out;
> }
>
> Swept::Plain Swept::plain(const IVec3& p, bool cull, bool box) const {
>   const SweepMethod& method = linear_move_sweep();
>   Plain best;
>   best.value = Interval(kInf, kInf);
>   for (std::size_t j = 0; j < moves_.size(); ++j) {
>     // What the box of the move says at least. Above 0 the point is outside what the move sweeps,
>     // where the value is a true distance and so not below the distance to the box.
>     const double lb = away(boxes_[j], p);
>     if (cull && lb > 0.0 && lb > best.value.hi()) {
>       continue;
>     }
>     const IVec3 q = p - IVec3(moves_[j].from);
>     const IVec3& m = spans_[j];
>     for (std::size_t k = 0; k < tool_.stages.size(); ++k) {
>       Least g;
>       if (box) {
>         g.value = method.range(tool_.stages[k], q, m);
>       } else {
>         g = method.eval(tool_.stages[k], q, m);
>       }
>       const double lo = lb > 0.0 ? std::max(g.value.lo(), lb) : g.value.lo();
>       const double hi = std::max(lo, g.value.hi());
>       if (hi < best.value.hi()) {
>         best.move = static_cast<std::uint32_t>(j);
>         best.stage = static_cast<std::uint32_t>(k);
>         best.at = g.at;
>       }
>       best.value = Interval(std::min(best.value.lo(), lo), std::min(best.value.hi(), hi));
>     }
>   }
>   return best;
> }
>
> std::size_t Swept::asked(const Vec3& p) const {
>   const double hi = plain(IVec3(p), true, false).value.hi();
>   std::size_t n = 0;
>   for (const Box3& b : boxes_) {
>     const double lb = away(b, IVec3(p));
>     n += (lb > 0.0 && lb > hi) ? 0 : 1;
>   }
>   return n;
> }
>
> SweptSample Swept::sample(const Vec3& p, bool cull) const {
>   const Plain f = plain(IVec3(p), cull, false);
>   SweptSample out;
>   out.value = f.value;
>   out.move = f.move;
>   out.stage = f.stage;
>   const Move& mv = moves_[f.move];
>   const Vec3 q = p - mv.from - f.at * (mv.to - mv.from);
>   const double r = hypot2(q.x, q.y);
>   const Slope s = stage_slope(tool_.stages[f.stage], r, q.z);
>   const Vec3 n = r > 0.0 ? Vec3{s.r * q.x / r, s.r * q.y / r, s.z} : Vec3{s.r, 0.0, s.z};
>   out.gradient = n;
>   out.upper_ok = true;
>   out.lower_ok = f.value.lo() > 0.0;
>   if (out.lower_ok) {
>     return out;  // outside: the least distance is the distance
>   }
>   // Inside, or on the surface. The value says how deep the point is in the tool at one place.
>   // The swept solid may be deeper. It is not when a point of its surface is that near: one
>   // point certainly inside and one certainly outside, a nudge apart, have such a point between
>   // them.
>   const double step = kNudge + 8.0 * (f.value.hi() - f.value.lo());
>   if (!std::isfinite(step)) {
>     return out;
>   }
>   const Vec3 on = p - f.value.mid() * n;
>   const Vec3 in = on - step * n;
>   const Vec3 beyond = on + step * n;
>   if (plain(IVec3(in), cull, false).value.hi() < 0.0 &&
>       plain(IVec3(beyond), cull, false).value.lo() > 0.0) {
>     out.has_closest = true;
>     out.closest = hull(IVec3(in), IVec3(beyond));
>     const double reach =
>         std::max(norm(IVec3(p) - IVec3(in)).hi(), norm(IVec3(p) - IVec3(beyond)).hi());
>     out.value = Interval(-reach, std::max(-reach, f.value.hi()));
>     out.lower_ok = true;
>   }
>   return out;
> }
>
> SweptRange Swept::over(const IVec3& box, bool cull) const {
>   SweptRange out;
>   out.value = plain(box, cull, true).value;
>   // The value at the middle, give or take the way to the farthest point of the box: the field
>   // changes by at most 1 per mm.
>   const double reach = rad(box);
>   if (std::isfinite(reach)) {
>     const Interval around = plain(IVec3(box.mid()), cull, false).value + Interval(-reach, reach);
>     out.value = Interval(
>         std::max(out.value.lo(), around.lo()),
>         std::max(std::max(out.value.lo(), around.lo()), std::min(out.value.hi(), around.hi())));
>   }
>   out.upper_ok = true;
>   out.lower_ok = out.value.lo() > 0.0;
>   return out;
> }
>
> }  // namespace fg::sweep
> ```
<!-- context:end -->

## Connections
- [[Limits]] - `imports` [EXTRACTED]
- [[LinearMoveSweep]] - `contains` [EXTRACTED]
- [[Sweptasked()]] - `contains` [EXTRACTED]
- [[Sweptasking_every_move()]] - `contains` [EXTRACTED]
- [[Sweptfirst()]] - `contains` [EXTRACTED]
- [[Sweptmake()]] - `contains` [EXTRACTED]
- [[Sweptover()]] - `contains` [EXTRACTED]
- [[Sweptplain()]] - `contains` [EXTRACTED]
- [[Sweptsample()]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[along_move()]] - `contains` [EXTRACTED]
- [[away()_1]] - `contains` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[cstring]] - `imports` [EXTRACTED]
- [[difference()]] - `contains` [EXTRACTED]
- [[feed()]] - `contains` [EXTRACTED]
- [[finite()_3]] - `contains` [EXTRACTED]
- [[level()]] - `contains` [EXTRACTED]
- [[linear_move_sweep()]] - `contains` [EXTRACTED]
- [[sha256.h]] - `imports` [EXTRACTED]
- [[sweep.h]] - `imports` [EXTRACTED]
- [[zero()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_40