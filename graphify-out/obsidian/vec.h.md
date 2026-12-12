---
source_file: "include/fieldgeom/core/vec.h"
type: "code"
community: "Community 185"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_185
---

# vec.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/core/vec.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/vec.h) · 87 lines

Recent commits:

- 2026-12-11 · `0749edafe` · Linux: the build runs on GitHub and passes, with the engine's own length of (x, y)
- 2026-12-03 · `d081c52d2` · P1.1: core types, B-rep data model, byte sources

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// Vectors, frames and rigid transforms in float64.
```

> [!abstract]- Full source (87 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // Vectors, frames and rigid transforms in float64.
> #pragma once
>
> #include <cmath>
>
> namespace fg {
>
> struct Vec3 {
>   double x = 0.0;
>   double y = 0.0;
>   double z = 0.0;
>   friend constexpr bool operator==(const Vec3&, const Vec3&) = default;
> };
>
> constexpr Vec3 operator+(Vec3 a, Vec3 b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
> constexpr Vec3 operator-(Vec3 a, Vec3 b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
> constexpr Vec3 operator-(Vec3 a) { return {-a.x, -a.y, -a.z}; }
> constexpr Vec3 operator*(double s, Vec3 a) { return {s * a.x, s * a.y, s * a.z}; }
> constexpr Vec3 operator*(Vec3 a, double s) { return s * a; }
> constexpr Vec3 operator/(Vec3 a, double s) { return {a.x / s, a.y / s, a.z / s}; }
> constexpr double dot(Vec3 a, Vec3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
> constexpr Vec3 cross(Vec3 a, Vec3 b) {
>   return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
> }
> inline double norm(Vec3 a) { return std::sqrt(dot(a, a)); }
> // The length of (x, y). The engine calls this and never the standard library's function for it:
> // that one is not rounded the same way by every C library, and the engine's answers are to be the
> // same bits on every computer. A square root, a sum and a product are fixed by IEEE 754. Measured
> // on 2026-12-11: the function of the Windows library gave these very bits in 1,800,000 of
> // 1,800,000 pairs, and was not the correctly rounded value in 34,345 of 200,000, where a library
> // that rounds correctly gives another last bit. The squares must not overflow: no length in the
> // engine is near 1e154.
> inline double hypot2(double x, double y) { return std::sqrt(x * x + y * y); }
> inline bool is_finite(Vec3 a) {
>   return std::isfinite(a.x) && std::isfinite(a.y) && std::isfinite(a.z);
> }
>
> // A right-handed orthonormal frame. It doubles as a rigid transform: the motion that carries the
> // world frame onto this frame, p -> origin + p.x * x + p.y * y + p.z * z.
> struct Frame3 {
>   Vec3 origin{};
>   Vec3 x{1.0, 0.0, 0.0};
>   Vec3 y{0.0, 1.0, 0.0};
>   Vec3 z{0.0, 0.0, 1.0};
>   friend constexpr bool operator==(const Frame3&, const Frame3&) = default;
> };
> using Transform = Frame3;
>
> // A point given in the frame's coordinates, in world coordinates. As a transform: applies it.
> constexpr Vec3 to_world(const Frame3& f, Vec3 local) {
>   return f.origin + local.x * f.x + local.y * f.y + local.z * f.z;
> }
> // A world point in the frame's coordinates. As a transform: applies its inverse.
> constexpr Vec3 to_local(const Frame3& f, Vec3 world) {
>   const Vec3 d = world - f.origin;
>   return {dot(d, f.x), dot(d, f.y), dot(d, f.z)};
> }
> // Rotates a direction, without the translation.
> constexpr Vec3 rotate(const Frame3& f, Vec3 v) { return v.x * f.x + v.y * f.y + v.z * f.z; }
> // The transform "first b, then a".
> constexpr Frame3 compose(const Frame3& a, const Frame3& b) {
>   return {to_world(a, b.origin), rotate(a, b.x), rotate(a, b.y), rotate(a, b.z)};
> }
> constexpr Frame3 inverse(const Frame3& f) {
>   return {{-dot(f.origin, f.x), -dot(f.origin, f.y), -dot(f.origin, f.z)},
>           {f.x.x, f.y.x, f.z.x},
>           {f.x.y, f.y.y, f.z.y},
>           {f.x.z, f.y.z, f.z.z}};
> }
>
> // A unit vector perpendicular to the unit vector d. Which one is arbitrary but fixed: the same
> // input always gives the same output.
> Vec3 any_perpendicular(Vec3 d);
>
> // Builds the frame with z along `axis` and x as close to `ref` as it can be while perpendicular
> // to z. Neither input needs to be normalized. Returns false, leaving `out` alone, when an input is
> // zero or not finite or when the two are parallel. `skew` receives the absolute cosine of the angle
> // between the two inputs: 0 when they were perpendicular already.
> bool make_frame(Vec3 origin, Vec3 axis, Vec3 ref, Frame3& out, double& skew);
>
> // How far a frame is from orthonormal: the largest absolute deviation among the three lengths
> // from 1 and the three dot products from 0.
> double orthonormality_error(const Frame3& f);
>
> }  // namespace fg
> ```
<!-- context:end -->

## Connections
- [[Frame3]] - `contains` [EXTRACTED]
- [[Module core (fg) vectors, transforms, Interval, ids, diagnostics, job context]] - `implements` [INFERRED]
- [[P1.1 core additions, B-rep data model, byte sources]] - `implements` [INFERRED]
- [[Transform_4]] - `contains` [EXTRACTED]
- [[Vec3]] - `contains` [EXTRACTED]
- [[apisimulate.h]] - `imports` [EXTRACTED]
- [[bezier.h]] - `imports` [EXTRACTED]
- [[brepcheck.h]] - `imports` [EXTRACTED]
- [[brepcurvature.h]] - `imports` [EXTRACTED]
- [[brepmodel.h]] - `imports` [EXTRACTED]
- [[brick_engine.h]] - `imports` [EXTRACTED]
- [[brick_scene.h]] - `imports` [EXTRACTED]
- [[bricks.h]] - `imports` [EXTRACTED]
- [[budget.h]] - `imports` [EXTRACTED]
- [[camera.h]] - `imports` [EXTRACTED]
- [[cells.h]] - `imports` [EXTRACTED]
- [[checks.h]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[compare.h]] - `imports` [EXTRACTED]
- [[compose()]] - `contains` [EXTRACTED]
- [[core_test.cpp]] - `imports` [EXTRACTED]
- [[cross()_3]] - `contains` [EXTRACTED]
- [[curves.h]] - `imports` [EXTRACTED]
- [[cut_support.h]] - `imports` [EXTRACTED]
- [[dfm.h]] - `imports` [EXTRACTED]
- [[direct.h]] - `imports` [EXTRACTED]
- [[dot()_5]] - `contains` [EXTRACTED]
- [[edit.h]] - `imports` [EXTRACTED]
- [[edit_test.cpp]] - `imports` [EXTRACTED]
- [[elements.h]] - `imports` [EXTRACTED]
- [[engine.h]] - `imports` [EXTRACTED]
- [[evaluator.h]] - `imports` [EXTRACTED]
- [[export.h]] - `imports` [EXTRACTED]
- [[face_set.h]] - `imports` [EXTRACTED]
- [[face_set_data.h]] - `imports` [EXTRACTED]
- [[formula_edges.cpp]] - `imports` [EXTRACTED]
- [[frames.h]] - `imports` [EXTRACTED]
- [[freeform_trial.h]] - `imports` [EXTRACTED]
- [[hypot2()]] - `contains` [EXTRACTED]
- [[importer.h]] - `imports` [EXTRACTED]
- [[inverse()]] - `contains` [EXTRACTED]
- [[is_finite()]] - `contains` [EXTRACTED]
- [[ivec.h]] - `imports` [EXTRACTED]
- [[kernel.h]] - `imports` [EXTRACTED]
- [[norm()_3]] - `contains` [EXTRACTED]
- [[operator+()_3]] - `contains` [EXTRACTED]
- [[own_frame.h]] - `imports` [EXTRACTED]
- [[patch.h]] - `imports` [EXTRACTED]
- [[primitive.h]] - `imports` [EXTRACTED]
- [[profile.h]] - `imports` [EXTRACTED]
- [[program.h]] - `imports` [EXTRACTED]
- [[query.h]] - `imports` [EXTRACTED]
- [[querycurvature.h]] - `imports` [EXTRACTED]
- [[reader_fuzz_test.cpp]] - `imports` [EXTRACTED]
- [[reader_impl.h]] - `imports` [EXTRACTED]
- [[recognise.h]] - `imports` [EXTRACTED]
- [[rotate()]] - `contains` [EXTRACTED]
- [[scene_support.h]] - `imports` [EXTRACTED]
- [[stl.h]] - `imports` [EXTRACTED]
- [[surface.h]] - `imports` [EXTRACTED]
- [[sweep.h]] - `imports` [EXTRACTED]
- [[tessellate.h]] - `imports` [EXTRACTED]
- [[to_local()]] - `contains` [EXTRACTED]
- [[to_world()_1]] - `contains` [EXTRACTED]
- [[vec.cpp]] - `imports` [EXTRACTED]
- [[view.cpp]] - `imports` [EXTRACTED]
- [[witness.h]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_185