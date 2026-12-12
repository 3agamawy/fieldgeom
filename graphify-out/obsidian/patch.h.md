---
source_file: "include/fieldgeom/brep/patch.h"
type: "code"
community: "Community 185"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_185
---

# patch.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/brep/patch.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/patch.h) · 193 lines

Recent commits:

- 2026-12-08 · `74dccfc78` · brep, gpu: freeform faces in the bricks, answered whole on the GPU (in progress)
- 2026-12-08 · `71b6088db` · A solid whose surface passes through itself is read as one body
- 2026-12-08 · `596a825f1` · Freeform faces: B-spline surfaces and surfaces of revolution and extrusion get exact-bound distances

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// Freeform faces: B-spline surfaces, surfaces of revolution and surfaces of linear extrusion.
//
// A surface is cut at its knots into patches. A patch is a polynomial in two parameters, or a
// quotient of polynomials, written with its control points (a Bezier patch). A surface of
// revolution and one of extrusion are written exactly that way too.
//
// The nearest point of a face is found by cutting patches in two until each part is settled. A
// part is settled when it is proven to be farther away than a point already found, or when the
// squared distance is proven to have one low point on it, which Newton's steps then find to
// rounding. Next to the centre of a curved surface neither can be proven. There the parts are cut
// until a bound from their control points is within kPatchGap of a point found. So every answer is
// an interval that contains the exact distance.
```

> [!abstract]- Full source (193 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // Freeform faces: B-spline surfaces, surfaces of revolution and surfaces of linear extrusion.
> //
> // A surface is cut at its knots into patches. A patch is a polynomial in two parameters, or a
> // quotient of polynomials, written with its control points (a Bezier patch). A surface of
> // revolution and one of extrusion are written exactly that way too.
> //
> // The nearest point of a face is found by cutting patches in two until each part is settled. A
> // part is settled when it is proven to be farther away than a point already found, or when the
> // squared distance is proven to have one low point on it, which Newton's steps then find to
> // rounding. Next to the centre of a curved surface neither can be proven. There the parts are cut
> // until a bound from their control points is within kPatchGap of a point found. So every answer is
> // an interval that contains the exact distance.
> #pragma once
>
> #include <cstdint>
> #include <functional>
> #include <limits>
> #include <span>
> #include <vector>
>
> #include "fieldgeom/brep/kernel.h"
> #include "fieldgeom/brep/model.h"
> #include "fieldgeom/core/ivec.h"
> #include "fieldgeom/core/vec.h"
>
> namespace fg::brep {
>
> // How wide an answer may stay where no single low point can be proven, in millimetres. A point
> // that needs very many cuts may get a wider one.
> inline constexpr double kPatchGap = 5e-5;
>
> // A control point times its weight, and the weight.
> struct Control {
>   double x = 0.0;
>   double y = 0.0;
>   double z = 0.0;
>   double w = 1.0;
> };
>
> // A whole surface as a grid of patches. Patch (i, j) covers [ku[i], ku[i+1]] x [kv[j], kv[j+1]].
> struct PatchSurface {
>   int du = 1;  // the degree in u, and in v
>   int dv = 1;
>   bool rational = false;  // false: every weight is exactly 1
>   std::vector<double> ku;
>   std::vector<double> kv;
>   std::vector<Control> points;  // patch by patch, each one row after row: [a * (dv + 1) + b]
>   // Ends that are only there because a surface without an end was cut off: at the first and last u
>   // and v, as bits 0 to 3. A face that reaches one of them is not bounded.
>   std::uint8_t open = 0;
>   // Every point of the surface is within this of the exact one.
>   double error = 0.0;
>
>   int size() const { return (du + 1) * (dv + 1); }
>   std::size_t patches() const { return (ku.size() - 1) * (kv.size() - 1); }
> };
>
> // The surface of a face whose surface is freeform. A surface without an end is made as large as
> // the face's boundary needs. Returns nullptr, or the reason why it cannot be evaluated, as words
> // that finish the sentence "its surface ...".
> const char* patches_of(const Model& m, const Face& face, PatchSurface& out);
>
> struct SurfacePoint {
>   Vec3 at;
>   Vec3 u;  // the first and second derivatives
>   Vec3 v;
>   Vec3 uu;
>   Vec3 uv;
>   Vec3 vv;
> };
> SurfacePoint point_at(const PatchSurface& s, double u, double v);
>
> // What a freeform face says about a point.
> struct PatchFoot {
>   // The distance to the places of the face that are not on its boundary edges, as far as it is
>   // below the limit asked with. `lo` is infinite when there is none. `hi` is infinite when no
>   // such place is certain to be inside the face.
>   double lo = std::numeric_limits<double>::infinity();
>   double hi = std::numeric_limits<double>::infinity();
>   Vec3 at;      // the nearest place found. It is inside the face when `hi` is finite
>   Vec3 normal;  // the surface's normal there, of length 1, or zero where it has none
>   double u = 0.0;
>   double v = 0.0;
>   // +1: the point is on the side the surface's normal points to. -1: on the other side.
>   // 0: not certain.
>   int side = 0;
> };
>
> // A place where a ray passes through a freeform surface.
> struct PatchCrossing {
>   double t = 0.0;  // how far along the ray
>   Vec3 at;
>   int side = 0;      // +1: the ray goes to the side the surface's normal points to. -1: it comes
>                      // from there
>   Tri in = Tri::No;  // is the place inside the face
> };
>
> // One edge of a face's boundary, run the way its loop runs it.
> struct BoundaryRun {
>   std::function<bool(double, Vec3&)> at;  // the point at t, from 0 at the start to 1 at the end
>   int steps = 16;                         // how many equal steps show its shape
> };
>
> class PatchFace {
>  public:
>   // Prepares a face. `sense` is +1 when the face's normal is its surface's, and -1 otherwise.
>   // `runs` holds the boundary without the edges that the face uses twice. Returns nullptr, or
>   // the reason as words that finish the sentence "its boundary ...".
>   const char* build(PatchSurface surface, double sense, std::span<const BoundaryRun> runs,
>                     double tolerance);
>
>   const PatchSurface& surface() const { return surface_; }
>   // A box around the face.
>   const Box3& box() const { return box_; }
>   // Boxes that together hold the face, at most `most` of them.
>   std::vector<Box3> boxes(std::size_t most) const;
>   std::size_t leaves() const { return leaves_.size(); }
>   // The middle of a leaf and the surface's normal there. False when that is not inside the face.
>   bool middle(std::size_t leaf, Vec3& at, Vec3& normal) const;
>
>   // `limit`: a distance to the face that is known already, say from its edges.
>   PatchFoot nearest(const Vec3& p, double limit) const;
>   // The nearest point of the surface where it is next to the face, inside the face or not.
>   PatchFoot nearest_untrimmed(const Vec3& p) const;
>   // Every place where the ray p + t way, t > 0, passes through the surface next to the face. False:
>   // not certain, because the ray touches the surface, starts on it, or comes within `margin` of a
>   // side of one of the leaves. `way` has length 1.
>   bool crossings(const Vec3& p, const Vec3& way, double margin,
>                  std::vector<PatchCrossing>& out) const;
>   // Is the surface's point at (u, v) inside the face? Maybe: too close to the boundary to tell.
>   Tri inside(double u, double v) const;
>   // The surface's normal next to a point of the face or of its boundary, with everything it may
>   // be when that point is only known to within `off`. False when there is none.
>   bool normal_near(const Vec3& x, double off, IVec3& normal) const;
>
>  private:
>   struct Leaf {
>     std::uint32_t first = 0;  // its control points, in points_
>     double u0 = 0.0, u1 = 0.0, v0 = 0.0, v1 = 0.0;
>     bool cut = true;  // the face's boundary passes through it
>     Box3 box;
>   };
>   // A straight piece of the boundary in the plane of the parameters, the face on its left.
>   struct Side {
>     double a[2];
>     double b[2];
>     double band = 0.0;  // the true boundary is within this of it
>     std::uint32_t before = kNoIndex;
>     std::uint32_t after = kNoIndex;
>   };
>   struct Node {
>     Box3 box;
>     std::uint32_t child[2] = {kNoIndex, kNoIndex};
>     std::uint32_t first = 0;
>     std::uint32_t count = 0;
>   };
>   struct Node2 {
>     double lo[2];
>     double hi[2];
>     double band = 0.0;  // the widest of the sides below it
>     std::uint32_t child[2] = {kNoIndex, kNoIndex};
>     std::uint32_t first = 0;
>     std::uint32_t count = 0;
>   };
>   friend class PatchExport;
>   friend class PatchRay;
>   friend class PatchSolver;
>   friend class PatchTracer;
>
>   void cut_into_leaves();
>   void grow(std::uint32_t first, std::uint32_t count);
>   void grow_sides(std::uint32_t first, std::uint32_t count);
>   // Does the boundary pass through this part of the parameters?
>   bool meets(double u0, double u1, double v0, double v1) const;
>   void finish();
>
>   PatchSurface surface_;
>   double scale_[2] = {1.0, 1.0};  // a step in u or v times this is about as long as on the surface
>   std::vector<Leaf> leaves_;
>   std::vector<Control> points_;
>   std::vector<Node> nodes_;
>   std::vector<Side> sides_;
>   std::vector<Node2> side_nodes_;
>   std::vector<std::uint32_t> side_order_;
>   Box3 box_;
>   double reach_ = 0.0;
>   std::uint8_t ends_ = 0;  // where the surface ends, and does not close on itself or run together
>                            // in a point: at the first and last u and v, as bits 0 to 3
> };
>
> }  // namespace fg::brep
> ```
<!-- context:end -->

## Connections
- [[BoundaryRun]] - `contains` [EXTRACTED]
- [[Control]] - `contains` [EXTRACTED]
- [[PatchCrossing]] - `contains` [EXTRACTED]
- [[PatchFace]] - `contains` [EXTRACTED]
- [[PatchFoot]] - `contains` [EXTRACTED]
- [[PatchSurface]] - `contains` [EXTRACTED]
- [[SurfacePoint]] - `contains` [EXTRACTED]
- [[brepcheck.cpp]] - `imports` [EXTRACTED]
- [[brepcurvature.h]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[curvature_test.cpp]] - `imports` [EXTRACTED]
- [[face_set_data.h]] - `imports` [EXTRACTED]
- [[freeform_trial.cpp]] - `imports` [EXTRACTED]
- [[freeform_trial.cpp_1]] - `imports` [EXTRACTED]
- [[functional]] - `imports` [EXTRACTED]
- [[ivec.h]] - `imports` [EXTRACTED]
- [[kernel.h]] - `imports` [EXTRACTED]
- [[limits_1]] - `imports` [EXTRACTED]
- [[model_37]] - `imports` [EXTRACTED]
- [[patch.cpp]] - `imports` [EXTRACTED]
- [[patch_math.h]] - `imports` [EXTRACTED]
- [[patch_pieces.h]] - `imports` [EXTRACTED]
- [[patch_ray.cpp]] - `imports` [EXTRACTED]
- [[patch_test.cpp]] - `imports` [EXTRACTED]
- [[patch_trim.cpp]] - `imports` [EXTRACTED]
- [[span_45]] - `imports` [EXTRACTED]
- [[vec.h]] - `imports` [EXTRACTED]
- [[vector_155]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_185