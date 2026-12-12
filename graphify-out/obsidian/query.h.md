---
source_file: "include/fieldgeom/query/query.h"
type: "code"
community: "Community 185"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_185
---

# query.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/query/query.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/query/query.h) · 96 lines

Recent commits:

- 2026-12-11 · `203cdb1b1` · Phase 2, first milestone: the first cut, stock states, frames, and limits of memory and time
- 2026-12-08 · `6461e93ee` · query: ray_cast, marching by the proven lower bound
- 2026-12-05 · `7974c240b` · fg view: slices through the field, drawn in the 3D view
- 2026-12-05 · `814fc2aec` · api, query: load and evaluation jobs, probe and closest point

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// Queries on a field (docs/ARCHITECTURE.md, section 10). P2 has the first two: the probe and the
// closest point. They take the compiled program. The spatial index and the backend that make a
// query fast join it in P3.
//
// Every answer carries its status and its bound. What is not certified is said to be so, and no
// point is given that the evaluator could not stand behind.
```

> [!abstract]- Full source (96 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // Queries on a field (docs/ARCHITECTURE.md, section 10). P2 has the first two: the probe and the
> // closest point. They take the compiled program. The spatial index and the backend that make a
> // query fast join it in P3.
> //
> // Every answer carries its status and its bound. What is not certified is said to be so, and no
> // point is given that the evaluator could not stand behind.
> #pragma once
>
> #include <cstdint>
> #include <span>
> #include <vector>
>
> #include "fieldgeom/compile/program.h"
> #include "fieldgeom/core/vec.h"
> #include "fieldgeom/eval/evaluator.h"
>
> namespace fg::query {
>
> // The field at a point: value, error bound, gradient, patch and status.
> eval::Sample probe(const compile::Program& program, const Vec3& p,
>                    const eval::EvalOptions& options = {});
>
> struct Closest {
>   // True where the result is certified: the witness check found the nearest surface point
>   // (docs/ARCHITECTURE.md, section 6.2). The search that finds it everywhere else is not built
>   // yet, so elsewhere no point is given.
>   bool found = false;
>   Vec3 point;                // within point_error of a nearest point of the surface
>   double point_error = 0.0;  // mm
>   double distance = 0.0;     // from p to the surface, mm, never negative
>   double error_bound = 0.0;  // of the distance, with the meaning the status gives it
>   eval::PatchId patch;       // the surface the point lies on
>   eval::Status status = eval::Status::Unknown;
> };
> Closest closest_point(const compile::Program& program, const Vec3& p);
>
> // Where a ray first meets the surface: what a click in a picture asks.
> struct RayHit {
>   bool hit = false;
>   // True: nothing of the surface was passed on the way. False: part of the way leads through a
>   // region where nothing certain is known. Without a hit, `t` says how far it was followed.
>   bool certain = true;
>   bool started_inside = false;  // the ray starts in the material: the hit is its start
>   double t = 0.0;               // how far along the ray, mm
>   Vec3 point;
>   double within = 0.0;  // the surface is no farther from `point` than this, mm
>   eval::Sample sample;  // the field there
>   std::uint32_t steps = 0;
> };
> // `way` needs no unit length. Nothing beyond t_max is looked at. Each step is as long as the field
> // says is certainly free, so a wall cannot be missed. Next to the surface it goes on in steps of a
> // hundred thousandth of a millimetre, or a quarter of what the field leaves open there.
> // A ray that skims a face less than 0.05 mm above it can count as a hit: `within` says how far off.
> RayHit ray_cast(const compile::Program& program, const Vec3& origin, const Vec3& way, double t_max);
>
> // A planar cut through the field: nx by ny points on a rectangle of width by height millimetres,
> // centred on the plane's origin, with its sides along the plane's x and y axes.
> struct SliceRequest {
>   Frame3 plane;
>   double width = 0.0;
>   double height = 0.0;
>   std::uint32_t nx = 0;  // points along x, at least 2
>   std::uint32_t ny = 0;  // points along y, at least 2
> };
> // The points of a slice, row by row: point (i, j) is entry j * nx + i and lies at
> // (-width / 2 + i * width / (nx - 1), -height / 2 + j * height / (ny - 1)) in the plane. Empty
> // for a request with fewer than 2 points a side.
> std::vector<Vec3> slice_points(const SliceRequest& request);
> // The field at those points. `out` must have nx * ny entries. A large slice belongs in an
> // evaluation job, which can be cancelled: hand it slice_points().
> void slice(const compile::Program& program, const SliceRequest& request,
>            std::span<eval::Sample> out);
>
> // The highest point of a shape over a window: the largest z at which a point (x, y, z) of the
> // window is in the shape (docs/specs/PHASE_2_M1.md, C1). The search splits boxes and keeps only
> // what the field's range says: a box that is certainly outside is dropped, and a box, or a
> // point on the floor of a box, that is certainly inside raises the height known so far. So `z`
> // encloses the height whatever the field looks like: nothing is decided by a value that has no
> // bound.
> struct Highest {
>   bool found = false;       // false: no box of the window was certainly in the shape
>   bool complete = true;     // false: the boxes ran out before `z` was as narrow as asked
>   Interval z;               // encloses the height when found. Its radius is the error bound
>   Vec3 at;                  // a point of the shape at the height z.lo()
>   std::uint64_t boxes = 0;  // boxes looked at
>   std::uint64_t cuts[3] = {0, 0, 0};  // how often a box was halved along x, y and z
>   Box3 last;                          // the last box looked at
> };
> // `window` gives the ranges of x and y, and the range of z that is searched. `width` is how wide
> // `z` may be at most, in mm. `most_boxes` ends a search that does not get there.
> Highest highest_point(const compile::Program& program, const Box3& window, double width,
>                       std::uint64_t most_boxes = 4'000'000);
>
> }  // namespace fg::query
> ```
<!-- context:end -->

## Connections
- [[Closest]] - `contains` [EXTRACTED]
- [[Highest]] - `contains` [EXTRACTED]
- [[RayHit]] - `contains` [EXTRACTED]
- [[SliceRequest]] - `contains` [EXTRACTED]
- [[api_test.cpp]] - `imports` [EXTRACTED]
- [[benchmain.cpp]] - `imports` [EXTRACTED]
- [[cli_test.cpp]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[curvature_test.cpp]] - `imports` [EXTRACTED]
- [[determinism_test.cpp]] - `imports` [EXTRACTED]
- [[evaluator.h]] - `imports` [EXTRACTED]
- [[feature_test.cpp]] - `imports` [EXTRACTED]
- [[mesh_test.cpp]] - `imports` [EXTRACTED]
- [[probe.cpp]] - `imports` [EXTRACTED]
- [[probe.h]] - `imports` [EXTRACTED]
- [[program.h]] - `imports` [EXTRACTED]
- [[query.cpp]] - `imports` [EXTRACTED]
- [[ray_test.cpp]] - `imports` [EXTRACTED]
- [[service.cpp]] - `imports` [EXTRACTED]
- [[span_51]] - `imports` [EXTRACTED]
- [[surface_paths.cpp]] - `imports` [EXTRACTED]
- [[sweep_test.cpp]] - `imports` [EXTRACTED]
- [[vec.h]] - `imports` [EXTRACTED]
- [[vector_167]] - `imports` [EXTRACTED]
- [[view.h]] - `imports` [EXTRACTED]
- [[view_test.cpp]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_185