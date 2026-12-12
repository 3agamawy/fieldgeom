---
source_file: "include/fieldgeom/brep/kernel.h"
type: "code"
community: "Community 185"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_185
---

# kernel.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/brep/kernel.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/kernel.h) · 124 lines

Recent commits:

- 2026-12-08 · `74dccfc78` · brep, gpu: freeform faces in the bricks, answered whole on the GPU (in progress)
- 2026-12-08 · `71b6088db` · A solid whose surface passes through itself is read as one body
- 2026-12-05 · `70277d37d` · brep kernel: a ray may start on a surface when the caller asks
- 2026-12-05 · `1e17a5f8c` · brep: the geometry kernel of imported solids (P2 face set, steps 1 and 2)

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// The closed-form geometry behind an imported solid: the nearest point of an edge and of a
// surface, the roots of a polynomial, and where a ray meets a surface. Everything is computed on
// intervals, so each result contains the exact answer for the numbers the model states.
//
// No angle is ever computed. A position on a circle or an ellipse is the pair (cos t, sin t),
// called a direction here, and every test on it is a sign of a product. That keeps results the
// same on every platform: only add, subtract, multiply, divide and square root are used.
```

> [!abstract]- Full source (124 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // The closed-form geometry behind an imported solid: the nearest point of an edge and of a
> // surface, the roots of a polynomial, and where a ray meets a surface. Everything is computed on
> // intervals, so each result contains the exact answer for the numbers the model states.
> //
> // No angle is ever computed. A position on a circle or an ellipse is the pair (cos t, sin t),
> // called a direction here, and every test on it is a sign of a product. That keeps results the
> // same on every platform: only add, subtract, multiply, divide and square root are used.
> #pragma once
>
> #include <cstdint>
> #include <span>
> #include <vector>
>
> #include "fieldgeom/brep/model.h"
> #include "fieldgeom/core/interval.h"
> #include "fieldgeom/core/ivec.h"
> #include "fieldgeom/core/vec.h"
>
> namespace fg::brep {
>
> // An answer that is allowed to say "the numbers cannot tell".
> enum class Tri : std::uint8_t { No, Yes, Maybe };
>
> // A direction in the plane of a curve: (cos t, sin t) times any positive length.
> struct Dir2 {
>   double c = 1.0;
>   double s = 0.0;
> };
>
> // How much of a closed curve a stretch covers.
> enum class Sweep : std::uint8_t { Minor, Half, Major, Full };  // less than half, half, more, all
>
> // The stretch of a curve that an edge covers, always in the direction of increasing parameter
> // (for a circle or an ellipse: counter-clockwise seen from the tip of the frame's z).
> struct Stretch {
>   CurveKind kind = CurveKind::Line;  // Line, Circle or Ellipse
>   Frame3 frame;                      // line: origin + t * x
>   double a = 0.0;                    // circle: the radius. Ellipse: the half axis along x
>   double b = 0.0;                    // circle: the radius. Ellipse: the half axis along y
>   double t0 = 0.0;                   // line: where the stretch starts, in mm along x
>   double t1 = 0.0;                   // line: where it ends, t0 < t1
>   Dir2 d0;                           // circle, ellipse: where the stretch starts
>   Dir2 d1;                           // circle, ellipse: where it ends
>   Sweep sweep = Sweep::Full;
> };
>
> // Is the direction (c, s) on the stretch, ends included? Circle and ellipse only.
> Tri on_stretch(const Stretch& st, const Interval& c, const Interval& s);
> // The point of a line at parameter t.
> IVec3 point_at(const Stretch& st, const Interval& t);
> // The point of a circle or an ellipse in the direction (c, s), which need not have length 1.
> // Not valid when the direction may be the zero vector.
> IVec3 point_at(const Stretch& st, const Interval& c, const Interval& s);
> // The two ends of the stretch. Of a full circle or ellipse: the point in the direction d0, twice.
> IVec3 start_of(const Stretch& st);
> IVec3 end_of(const Stretch& st);
> // A box that contains the whole curve of a stretch.
> Box3 box_of(const Stretch& st);
> // A box that contains the stretch. Less than half a turn of a large circle or ellipse gets a much
> // smaller one than the whole curve.
> Box3 stretch_box(const Stretch& st);
>
> // Where on a stretch its nearest point may lie.
> inline constexpr std::uint8_t kInside = 1;  // strictly between the ends
> inline constexpr std::uint8_t kStart = 2;
> inline constexpr std::uint8_t kEnd = 4;
>
> struct Nearest {
>   Interval distance;       // contains the distance from p to the stretch
>   IVec3 point;             // contains a point of the stretch no farther from p than distance.hi()
>   std::uint8_t where = 0;  // every place the nearest point may be: kInside, kStart, kEnd
> };
> // The point of the stretch nearest to p.
> Nearest nearest_on(const Stretch& st, const Vec3& p);
>
> // One of the five exact surfaces, prepared.
> struct SurfaceGeom {
>   SurfaceKind kind = SurfaceKind::Plane;
>   Frame3 frame;
>   double r = 0.0;  // sphere, cylinder: the radius. Cone: the radius at the origin. Torus: the tube
>   double big = 0.0;  // torus: the radius of the tube's centre circle
>   double k = 0.0;    // cone: the tangent of the half angle. The radius at height v is r + k v
> };
> // False when the surface is not one of the five kinds or its numbers describe no surface.
> bool prepare(const Surface& s, SurfaceGeom& out);
>
> struct Foot {
>   Interval distance;  // contains the distance from p to the whole, untrimmed surface
>   IVec3 point;        // contains a point of the surface no farther from p than distance.hi()
>   Interval side;      // > 0: p lies on the side the surface normal points to. < 0: the other side
>   IVec3 normal;       // the surface normal at the point (model.h says which way it points)
>   bool apex = false;  // the point is the apex of a cone. There the normal is minus the axis
> };
> // The point of the whole surface nearest to p. Where the nearest points form a family (p on an
> // axis, at a centre, on the centre circle of a torus) one member is returned.
> Foot foot(const SurfaceGeom& s, const Vec3& p);
> // The surface normal at the surface point nearest to q, for every q in the box. False where the
> // box may hold a point without one: on an axis, at a centre, at an apex.
> bool normal_at(const SurfaceGeom& s, const IVec3& q, IVec3& normal);
> // A box that contains the part of the surface between the heights z0 and z1 of its frame
> // (cylinder and cone), or all of it (sphere and torus). Not for a plane.
> Box3 box_of(const SurfaceGeom& s, double z0, double z1);
>
> struct Root {
>   Interval x;
>   bool simple = false;  // exactly one root lies in x, and the polynomial changes sign there
> };
> // Intervals that together contain every root in [lo, hi] of c[0] + c[1] x + ... + c[n] x^n, for
> // every choice of coefficients in their intervals. An interval marked simple holds exactly one.
> void roots(std::span<const Interval> c, double lo, double hi, std::vector<Root>& out);
>
> // Where the ray p + t d, t > 0, crosses the whole surface: one interval of t per crossing.
> // Returns false when a crossing cannot be placed for certain: the ray touches the surface, runs
> // along it, or starts on it. `d` must have length 1 within rounding. With `starts_on`, a ray
> // that starts on the surface is not a failure (except on a torus): the crossing at its start is
> // left out of `t` and reported there instead.
> bool ray_hits(const SurfaceGeom& s, const Vec3& p, const Vec3& d, std::vector<Interval>& t,
>               bool* starts_on = nullptr);
> // Can the ray p + t d, t > 0, meet the box grown by `pad`?
> bool ray_may_meet(const Box3& b, const Vec3& p, const Vec3& d, double pad);
>
> }  // namespace fg::brep
> ```
<!-- context:end -->

## Connections
- [[Dir2]] - `contains` [EXTRACTED]
- [[Foot]] - `contains` [EXTRACTED]
- [[Nearest]] - `contains` [EXTRACTED]
- [[Root]] - `contains` [EXTRACTED]
- [[Stretch]] - `contains` [EXTRACTED]
- [[SurfaceGeom]] - `contains` [EXTRACTED]
- [[Sweep]] - `contains` [EXTRACTED]
- [[Tri]] - `contains` [EXTRACTED]
- [[bezier.h]] - `imports` [EXTRACTED]
- [[brepcurvature.h]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[face_set.h]] - `imports` [EXTRACTED]
- [[face_set_data.h]] - `imports` [EXTRACTED]
- [[interval.h]] - `imports` [EXTRACTED]
- [[ivec.h]] - `imports` [EXTRACTED]
- [[kernel.cpp]] - `imports` [EXTRACTED]
- [[kernel_test.cpp]] - `imports` [EXTRACTED]
- [[model_37]] - `imports` [EXTRACTED]
- [[patch.h]] - `imports` [EXTRACTED]
- [[span_45]] - `imports` [EXTRACTED]
- [[vec.h]] - `imports` [EXTRACTED]
- [[vector_155]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_185