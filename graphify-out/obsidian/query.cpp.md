---
source_file: "src/query/query.cpp"
type: "code"
community: "Community 225"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_225
---

# query.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/query/query.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/query/query.cpp) · 230 lines

Recent commits:

- 2026-12-11 · `203cdb1b1` · Phase 2, first milestone: the first cut, stock states, frames, and limits of memory and time
- 2026-12-08 · `6461e93ee` · query: ray_cast, marching by the proven lower bound
- 2026-12-05 · `7974c240b` · fg view: slices through the field, drawn in the 3D view
- 2026-12-05 · `814fc2aec` · api, query: load and evaluation jobs, probe and closest point

> [!abstract]- Full source (230 lines)
> ```cpp
> #include "fieldgeom/query/query.h"
>
> #include <algorithm>
> #include <cmath>
> #include <limits>
> #include <queue>
>
> #include "fieldgeom/core/ivec.h"
>
> namespace fg::query {
>
> eval::Sample probe(const compile::Program& program, const Vec3& p,
>                    const eval::EvalOptions& options) {
>   return eval::evaluate(program, p, options).sample;
> }
>
> Closest closest_point(const compile::Program& program, const Vec3& p) {
>   const eval::Detail d = eval::evaluate(program, p);
>   Closest out;
>   out.distance = std::abs(d.sample.value);
>   out.error_bound = d.sample.error_bound;
>   out.patch = d.sample.patch;
>   out.status = d.sample.status;
>   if (d.sample.status == eval::Status::Certified && d.has_closest) {
>     out.found = true;
>     out.point = d.closest.mid();
>     out.point_error = rad(d.closest);
>   }
>   return out;
> }
>
> RayHit ray_cast(const compile::Program& program, const Vec3& origin, const Vec3& way,
>                 double t_max) {
>   RayHit out;
>   const double length = norm(way);
>   if (!(length > 0.0) || !std::isfinite(length) || !(t_max >= 0.0)) {
>     out.certain = false;
>     return out;
>   }
>   const Vec3 dir = way / length;
>   const auto at = [&](double t) { return eval::evaluate(program, origin + t * dir).distance; };
>   const auto finish = [&](double t) {
>     out.hit = true;
>     out.t = t;
>     out.point = origin + t * dir;
>     const eval::Detail d = eval::evaluate(program, out.point);
>     out.sample = d.sample;
>     out.within = std::max(std::abs(d.distance.lo()), std::abs(d.distance.hi()));
>     return out;
>   };
>   constexpr double kNear = 2e-6;
>   constexpr std::uint32_t kMostSteps = 10'000;
>   double t = 0.0;
>   for (; out.steps < kMostSteps && t <= t_max; ++out.steps) {
>     const Interval d = at(t);
>     if (d.hi() < 0.0) {
>       out.started_inside = t == 0.0;
>       return finish(t);
>     }
>     if (d.lo() > kNear) {
>       t += d.lo();
>       continue;
>     }
>     if (!std::isfinite(d.lo()) || !std::isfinite(d.hi())) {
>       out.certain = false;
>       out.t = t;
>       out.point = origin + t * dir;
>       return out;
>     }
>     // Next to the surface. Go on in small steps until the ray is inside, or away from it again.
>     const double stride = std::max(1e-5, 0.25 * (d.hi() - d.lo()));
>     if (stride > 1e-3) out.certain = false;  // hardly anything is known here
>     double step = 1e-7;
>     double before = t;
>     bool away = false;
>     for (int k = 0; k < 400 && !away; ++k) {
>       const double next = before + step;
>       const Interval there = at(next);
>       if (there.hi() < 0.0) {
>         double lo = before;
>         double hi = next;
>         while (hi - lo > 1e-9 * (1.0 + hi)) {
>           const double mid = 0.5 * (lo + hi);
>           (at(mid).hi() < 0.0 ? hi : lo) = mid;
>         }
>         return finish(0.5 * (lo + hi));
>       }
>       away = there.lo() > 2.0 * kNear;
>       before = next;
>       step = std::min(2.0 * step, stride);
>     }
>     if (!away) return finish(t);  // it runs along the surface
>     t = before;
>   }
>   if (t <= t_max) {
>     // Out of steps: it runs along the surface, close by, or nothing is certain here.
>     if (at(t).hi() < 0.05) return finish(t);
>     out.certain = false;
>   }
>   out.t = std::min(t, t_max);
>   out.point = origin + out.t * dir;
>   return out;
> }
>
> std::vector<Vec3> slice_points(const SliceRequest& r) {
>   std::vector<Vec3> out;
>   if (r.nx < 2 || r.ny < 2) return out;
>   out.reserve(std::size_t{r.nx} * r.ny);
>   for (std::uint32_t j = 0; j < r.ny; ++j) {
>     const double y = -0.5 * r.height + j * (r.height / (r.ny - 1));
>     for (std::uint32_t i = 0; i < r.nx; ++i) {
>       const double x = -0.5 * r.width + i * (r.width / (r.nx - 1));
>       out.push_back(r.plane.origin + x * r.plane.x + y * r.plane.y);
>     }
>   }
>   return out;
> }
>
> void slice(const compile::Program& program, const SliceRequest& request,
>            std::span<eval::Sample> out) {
>   const std::vector<Vec3> points = slice_points(request);
>   for (std::size_t k = 0; k < points.size() && k < out.size(); ++k) {
>     out[k] = probe(program, points[k]);
>   }
> }
>
> Highest highest_point(const compile::Program& program, const Box3& window, double width,
>                       std::uint64_t most_boxes) {
>   struct Entry {
>     Box3 box;
>     std::uint64_t seq = 0;
>   };
>   // The box that reaches highest first. Of two that reach as high, the older one: the order is
>   // fixed, so the answer is the same on every run.
>   const auto later = [](const Entry& a, const Entry& b) {
>     return a.box.hi.z != b.box.hi.z ? a.box.hi.z < b.box.hi.z : a.seq > b.seq;
>   };
>   std::priority_queue<Entry, std::vector<Entry>, decltype(later)> open(later);
>   constexpr double kInf = std::numeric_limits<double>::infinity();
>   Highest out;
>   double best = -kInf;   // a box certainly in the shape reaches this high
>   double above = -kInf;  // nothing of the shape is above this
>   std::uint64_t seq = 0;
>   open.push({window, seq++});
>   while (!open.empty()) {
>     const Entry e = open.top();
>     if (e.box.hi.z <= best) {
>       break;  // every box left ends below what is known
>     }
>     if (e.box.hi.z - best <= width || out.boxes >= most_boxes) {
>       above = std::max(above, e.box.hi.z);
>       out.complete = e.box.hi.z - best <= width;
>       break;
>     }
>     open.pop();
>     ++out.boxes;
>     out.last = e.box;
>     const Interval r = eval::field_range(program, IVec3(e.box));
>     if (r.lo() > 0.0) {
>       continue;  // certainly outside
>     }
>     const Vec3 mid = IVec3(e.box).mid();
>     if (r.hi() <= 0.0) {
>       if (e.box.hi.z > best) {
>         best = e.box.hi.z;
>         out.at = {mid.x, mid.y, e.box.hi.z};
>       }
>       continue;
>     }
>     // The box is partly in the shape, as far as its range tells. A point of its floor that is
>     // certainly in the shape raises the height known so far: the range at that one point says
>     // so, and nothing else is taken from it.
>     if (e.box.lo.z > best) {
>       const Vec3 floor{mid.x, mid.y, e.box.lo.z};
>       if (eval::field_range(program, IVec3(floor)).hi() <= 0.0) {
>         best = e.box.lo.z;
>         out.at = floor;
>       }
>     }
>     // Split the side that the range over the box owes most to: the one whose flattening, to
>     // the middle plane of the box, narrows the range most. A side that cannot be halved any more
>     // is left alone. With nothing to tell the sides apart, the longest one.
>     const double lo[3] = {e.box.lo.x, e.box.lo.y, e.box.lo.z};
>     const double hi[3] = {e.box.hi.x, e.box.hi.y, e.box.hi.z};
>     const double full = r.hi() - r.lo();
>     int cut = -1;
>     double most = 0.0;
>     for (int pass = 0; pass < 2 && cut < 0; ++pass) {
>       for (int d = 0; d < 3; ++d) {
>         const double half = 0.5 * (lo[d] + hi[d]);
>         if (!(lo[d] < half && half < hi[d])) continue;
>         double gain = hi[d] - lo[d];
>         if (pass == 0) {
>           Box3 flat = e.box;
>           (d == 0 ? flat.lo.x : d == 1 ? flat.lo.y : flat.lo.z) = half;
>           (d == 0 ? flat.hi.x : d == 1 ? flat.hi.y : flat.hi.z) = half;
>           const Interval thin = eval::field_range(program, IVec3(flat));
>           gain = full - (thin.hi() - thin.lo());
>         }
>         if (std::isfinite(gain) && gain > most) {
>           most = gain;
>           cut = d;
>         }
>       }
>     }
>     if (cut < 0) {
>       above = std::max(above, e.box.hi.z);  // a box of one number a side: it stays undecided
>       continue;
>     }
>     const double half = 0.5 * (lo[cut] + hi[cut]);
>     ++out.cuts[cut];
>     Entry a = e;
>     Entry b = e;
>     (cut == 0 ? a.box.hi.x : cut == 1 ? a.box.hi.y : a.box.hi.z) = half;
>     (cut == 0 ? b.box.lo.x : cut == 1 ? b.box.lo.y : b.box.lo.z) = half;
>     a.seq = seq++;
>     b.seq = seq++;
>     open.push(a);
>     open.push(b);
>   }
>   out.found = best > -kInf;
>   if (out.found) {
>     out.z = Interval(best, std::max(best, above));
>   } else {
>     out.complete = open.empty() && above == -kInf;
>   }
>   return out;
> }
>
> }  // namespace fg::query
> ```
<!-- context:end -->

## Connections
- [[Limits]] - `imports` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[closest_point()]] - `contains` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[highest_point()]] - `contains` [EXTRACTED]
- [[ivec.h]] - `imports` [EXTRACTED]
- [[probe()]] - `contains` [EXTRACTED]
- [[query.h]] - `imports` [EXTRACTED]
- [[queue]] - `imports` [EXTRACTED]
- [[ray_cast()]] - `contains` [EXTRACTED]
- [[slice()]] - `contains` [EXTRACTED]
- [[slice_points()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_225