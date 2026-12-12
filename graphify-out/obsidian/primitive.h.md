---
source_file: "include/fieldgeom/prim/primitive.h"
type: "code"
community: "Community 185"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_185
---

# primitive.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/prim/primitive.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/primitive.h) · 60 lines

Recent commits:

- 2026-12-05 · `1a50aae7a` · prim: the seven primitives (P2 criterion 2)

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// The seven primitives behind one interface: check the sizes, answer at a point, bound over a box.
// Everything here is in the primitive's own frame (see kernels.h). Placing a primitive in the
// world is the job of the leaf that holds it (fieldgeom/compile).
```

> [!abstract]- Full source (60 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // The seven primitives behind one interface: check the sizes, answer at a point, bound over a box.
> // Everything here is in the primitive's own frame (see kernels.h). Placing a primitive in the
> // world is the job of the leaf that holds it (fieldgeom/compile).
> #pragma once
>
> #include <array>
> #include <cstdint>
> #include <string>
> #include <string_view>
>
> #include "fieldgeom/core/interval.h"
> #include "fieldgeom/core/ivec.h"
> #include "fieldgeom/core/vec.h"
>
> namespace fg::prim {
>
> enum class Shape : std::uint8_t { Plane, Sphere, Box, Cylinder, Capsule, Cone, Torus };
> inline constexpr int kShapeCount = 7;
>
> // The sizes of one primitive, in the order kernels.h lists them:
> //   plane (nx, ny, nz, d)   sphere (r)        box (hx, hy, hz)   cylinder (r, h)
> //   capsule (r, h)          cone (r1, r2, h)  torus (R, r)
> // Entries that a shape does not use are zero.
> using Params = std::array<double, 8>;
>
> struct Sample {
>   Interval value;          // contains the exact signed distance
>   IVec3 closest;           // contains a point that is exactly on the surface: a nearest one
>   Vec3 gradient;           // unit vector, the direction in which the distance grows fastest
>   std::uint32_t face = 0;  // the face of the primitive that `closest` is on
> };
>
> std::string_view name(Shape);
> int param_count(Shape);
> // What is wrong with the sizes, or an empty string when they describe a shape.
> std::string check(Shape, const Params&);
>
> // Faces are numbered the same way for every size of a shape:
> //   box                      0..5 = x-, x+, y-, y+, z-, z+
> //   cylinder, capsule, cone  0 = side, 1 = bottom (the z- end), 2 = top (the z+ end)
> //   plane, sphere, torus     0, the only face
> // A cone keeps the number of a cap that has shrunk to a tip; that face is then never reported.
> int face_count(Shape);
> std::string_view face_name(Shape, std::uint32_t face);
>
> // A box that contains the whole surface. Infinite for a plane.
> Box3 bounds(Shape, const Params&);
>
> // Contains the signed distance of every point of the box.
> Interval range(Shape, const Params&, const IVec3& box);
>
> // The answer at a point. The point is passed as a box so that a point known only up to rounding,
> // as it is after a transform, can be given: each statement in Sample then holds for every point
> // of the box. A tie between faces goes to the lower face number, and two faces tie whenever the
> // arithmetic cannot tell which is nearer, as at the edge where they meet.
> Sample eval(Shape, const Params&, const IVec3& p);
>
> }  // namespace fg::prim
> ```
<!-- context:end -->

## Connections
- [[Array_15]] - `imports` [EXTRACTED]
- [[Params_3]] - `contains` [EXTRACTED]
- [[Sample]] - `contains` [EXTRACTED]
- [[Shape_2]] - `contains` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[face.cpp]] - `imports` [EXTRACTED]
- [[featurecheck.cpp]] - `imports` [EXTRACTED]
- [[interval.h]] - `imports` [EXTRACTED]
- [[ivec.h]] - `imports` [EXTRACTED]
- [[prim_support.h]] - `imports` [EXTRACTED]
- [[prim_test.cpp]] - `imports` [EXTRACTED]
- [[primitive.cpp]] - `imports` [EXTRACTED]
- [[program.h]] - `imports` [EXTRACTED]
- [[querycurvature.cpp]] - `imports` [EXTRACTED]
- [[string_148]] - `imports` [EXTRACTED]
- [[string_view_45]] - `imports` [EXTRACTED]
- [[vec.h]] - `imports` [EXTRACTED]
- [[view_slices.cpp]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_185