---
source_file: "src/query/query.cpp"
type: "code"
community: "Community 119"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_119
---

# query.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/query/query.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/query/query.cpp) · 125 lines

Recent commits:

- 2026-12-08 · `6461e93ee` · query: ray_cast, marching by the proven lower bound
- 2026-12-05 · `7974c240b` · fg view: slices through the field, drawn in the 3D view
- 2026-12-05 · `814fc2aec` · api, query: load and evaluation jobs, probe and closest point

> [!abstract]- Full source (125 lines)
> ```cpp
> #include "fieldgeom/query/query.h"
>
> #include <algorithm>
> #include <cmath>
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
> }  // namespace fg::query
> ```
<!-- context:end -->

## Connections
- [[algorithm]] - `imports` [EXTRACTED]
- [[closest_point()]] - `contains` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[ivec.h]] - `imports` [EXTRACTED]
- [[probe()]] - `contains` [EXTRACTED]
- [[query.h]] - `imports` [EXTRACTED]
- [[ray_cast()]] - `contains` [EXTRACTED]
- [[slice()]] - `contains` [EXTRACTED]
- [[slice_points()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_119