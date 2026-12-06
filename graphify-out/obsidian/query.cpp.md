---
source_file: "src/query/query.cpp"
type: "code"
community: "Expected Edge Data"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Edge_Data
---

# query.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/query/query.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/query/query.cpp) · 51 lines

Recent commits:

- 2026-12-05 · `7974c240` · fg view: slices through the field, drawn in the 3D view
- 2026-12-05 · `814fc2ae` · api, query: load and evaluation jobs, probe and closest point

> [!abstract]- Full source (51 lines)
> ```cpp
> #include "fieldgeom/query/query.h"
>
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
- [[closest_point()]] - `contains` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[ivec.h]] - `imports` [EXTRACTED]
- [[probe()]] - `contains` [EXTRACTED]
- [[query.h]] - `imports` [EXTRACTED]
- [[slice()]] - `contains` [EXTRACTED]
- [[slice_points()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Edge_Data