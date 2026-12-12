---
source_file: "include/fieldgeom/brep/curvature.h"
type: "code"
community: "Community 185"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_185
---

# brep/curvature.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/brep/curvature.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/curvature.h) · 62 lines

Recent commits:

- 2026-12-11 · `e7fd5d6b8` · Phase 1.5: three surface paths, scan read-outs, curvature, making checks, round features and their edits

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// The principal curvatures of one surface at one point (docs/specs/PHASE_1_5.md, step #10): in
// closed form for a plane, a sphere, a cylinder, a cone and a torus, and from one evaluation of
// the second derivatives for a freeform surface. Nothing here walks a tree of shapes.
//
// The sign. Every function takes `out`, a direction on the side the answer is for: the side the
// material's surface faces. A curvature is positive where the surface bulges towards `out` (a
// ball seen from outside: 1/r and 1/r) and negative where it is hollow (the wall of a hole seen
// from the hole: -1/r around and 0 along).
```

> [!abstract]- Full source (62 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // The principal curvatures of one surface at one point (docs/specs/PHASE_1_5.md, step #10): in
> // closed form for a plane, a sphere, a cylinder, a cone and a torus, and from one evaluation of
> // the second derivatives for a freeform surface. Nothing here walks a tree of shapes.
> //
> // The sign. Every function takes `out`, a direction on the side the answer is for: the side the
> // material's surface faces. A curvature is positive where the surface bulges towards `out` (a
> // ball seen from outside: 1/r and 1/r) and negative where it is hollow (the wall of a hole seen
> // from the hole: -1/r around and 0 along).
> #pragma once
>
> #include <cstdint>
> #include <memory>
>
> #include "fieldgeom/brep/face_set.h"
> #include "fieldgeom/brep/kernel.h"
> #include "fieldgeom/brep/patch.h"
> #include "fieldgeom/core/vec.h"
>
> namespace fg::brep {
>
> struct SurfaceCurvature {
>   bool found = false;
>   bool closed_form = false;  // found and false: from the second derivatives at the point
>   double k1 = 0.0;           // 1/mm, k1 >= k2
>   double k2 = 0.0;
>   Vec3 d1;               // of length 1, along the surface: the direction of k1
>   Vec3 d2;               // and of k2, square to d1
>   Vec3 normal;           // of length 1, square to the surface, on the side of `out`
>   const char* why = "";  // not found: why
> };
>
> // `p` is a point of the surface, or one beside it: the answer is for the place of the surface
> // next to p.
> SurfaceCurvature curvature(const SurfaceGeom& g, const Vec3& p, const Vec3& out);
> // At the parameters (u, v), from one call of point_at().
> SurfaceCurvature curvature(const PatchSurface& s, double u, double v, const Vec3& out);
>
> // The surface that a face of a solid lies on. `face` is an index into Model::faces.
> struct FaceSurface {
>   bool found = false;
>   SurfaceGeom g;                          // when `free` is null
>   std::shared_ptr<const PatchFace> free;  // a freeform face
>   const char* why = "";
> };
> FaceSurface surface_of(const FaceSet& set, std::uint32_t face);
>
> // The curvature of the surface a face lies on, next to p: the closed form, or for a freeform face
> // one search for the nearest place and one evaluation of the second derivatives there.
> SurfaceCurvature curvature(const FaceSurface& s, const Vec3& p, const Vec3& out);
> SurfaceCurvature curvature(const FaceSet& set, std::uint32_t face, const Vec3& p, const Vec3& out);
>
> // The place of an untrimmed surface next to p, and the surface's normal there (either of the two).
> struct SurfaceFoot {
>   bool found = false;
>   Vec3 point;
>   Vec3 normal;
> };
> SurfaceFoot foot_on(const FaceSurface& s, const Vec3& p);
>
> }  // namespace fg::brep
> ```
<!-- context:end -->

## Connections
- [[FaceSurface]] - `contains` [EXTRACTED]
- [[Memory_4]] - `imports` [EXTRACTED]
- [[SurfaceCurvature]] - `contains` [EXTRACTED]
- [[SurfaceFoot]] - `contains` [EXTRACTED]
- [[brepcurvature.cpp]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[curvature_test.cpp]] - `imports` [EXTRACTED]
- [[face_set.h]] - `imports` [EXTRACTED]
- [[kernel.h]] - `imports` [EXTRACTED]
- [[patch.h]] - `imports` [EXTRACTED]
- [[querycurvature.h]] - `imports` [EXTRACTED]
- [[vec.h]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_185