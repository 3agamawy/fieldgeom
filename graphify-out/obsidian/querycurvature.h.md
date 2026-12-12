---
source_file: "include/fieldgeom/query/curvature.h"
type: "code"
community: "Community 185"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_185
---

# query/curvature.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/query/curvature.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/query/curvature.h) · 93 lines

Recent commits:

- 2026-12-11 · `e7fd5d6b8` · Phase 1.5: three surface paths, scan read-outs, curvature, making checks, round features and their edits

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// Curvature at a point of the surface, on the face that wins there (docs/specs/PHASE_1_5.md,
// step #10), and the surface a face lies on, found from its record.
//
// The field says which face wins at the point. Only that one face is then asked for its second
// order: in closed form where it is a plane, a sphere, a cylinder, a cone or a torus, from one
// evaluation of its second derivatives where it is freeform, and from four evaluations of the
// one piece's own gradient where the nearest place is not inside a smooth face (the round that
// an offset puts on an edge, a swept or turned piece). No second derivative is carried through
// the tree of the shape, on the processor or on the GPU.
//
// The sign follows the field: positive where the material bulges out (a ball: 1/r and 1/r),
// negative where it is hollow (the wall of a hole: -1/r around the hole and 0 along it).
```

> [!abstract]- Full source (93 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // Curvature at a point of the surface, on the face that wins there (docs/specs/PHASE_1_5.md,
> // step #10), and the surface a face lies on, found from its record.
> //
> // The field says which face wins at the point. Only that one face is then asked for its second
> // order: in closed form where it is a plane, a sphere, a cylinder, a cone or a torus, from one
> // evaluation of its second derivatives where it is freeform, and from four evaluations of the
> // one piece's own gradient where the nearest place is not inside a smooth face (the round that
> // an offset puts on an edge, a swept or turned piece). No second derivative is carried through
> // the tree of the shape, on the processor or on the GPU.
> //
> // The sign follows the field: positive where the material bulges out (a ball: 1/r and 1/r),
> // negative where it is hollow (the wall of a hole: -1/r around the hole and 0 along it).
> #pragma once
>
> #include <cstdint>
> #include <string>
>
> #include "fieldgeom/brep/curvature.h"
> #include "fieldgeom/compile/program.h"
> #include "fieldgeom/core/patch_id.h"
> #include "fieldgeom/core/vec.h"
> #include "fieldgeom/eval/evaluator.h"
>
> namespace fg::query {
>
> enum class CurvatureBy : std::uint8_t {
>   None,               // no answer
>   ClosedForm,         // the face's own formula
>   SecondDerivatives,  // one evaluation of a freeform face's second derivatives
>   Differences         // four evaluations of the one piece's gradient, beside the point
> };
> constexpr const char* to_string(CurvatureBy by) {
>   switch (by) {
>     case CurvatureBy::None:
>       return "none";
>     case CurvatureBy::ClosedForm:
>       return "closed form";
>     case CurvatureBy::SecondDerivatives:
>       return "second derivatives";
>     case CurvatureBy::Differences:
>       return "differences";
>   }
>   return "?";
> }
>
> struct Curvature {
>   bool found = false;
>   CurvatureBy by = CurvatureBy::None;
>   double k1 = 0.0;  // 1/mm, k1 >= k2
>   double k2 = 0.0;
>   Vec3 d1;      // of length 1, along the surface: the direction of k1
>   Vec3 d2;      // and of k2
>   Vec3 normal;  // of length 1, out of the material
>   Vec3 point;   // the point of the surface the answer is for
>   PatchId patch;
>   double off = 0.0;  // how far the point asked about was from the surface, mm
>   eval::Status status = eval::Status::Unknown;  // of the field's answer at the point
>   // What the second order cost: evaluations of the one winning piece. 1 for a closed form or for
>   // second derivatives, 4 for differences, 0 without an answer. Never a walk over the tree.
>   std::uint32_t evaluations = 0;
>   std::string why;  // not found: why
>
>   // The radius that goes with a curvature, mm. Infinite for a flat direction. Negative: hollow.
>   static double radius(double k) { return 1.0 / k; }
> };
>
> // `p` is a point of the surface, or beside it by less than `reach`. The answer is for the point of
> // the surface next to p.
> Curvature curvature(const compile::Program& program, const Vec3& p, double reach = 1e-3);
>
> // The surface a face lies on, from its record. `surface` is in the own frame of the piece.
> struct FaceGeometry {
>   bool found = false;      // the face has a surface of its own that can be asked
>   bool piece = false;      // `leaf` and `face` are set, with a surface or without
>   std::uint32_t leaf = 0;  // index into Program::leaves
>   std::uint32_t face = 0;  // the face of that piece
>   brep::FaceSurface surface;
>   const char* why = "";
> };
> FaceGeometry face_geometry(const compile::Program& program, PatchId patch);
>
> // The place of the face's whole, untrimmed surface next to p, in world axes, and the surface's
> // normal there (either of its two).
> struct FaceFoot {
>   bool found = false;
>   Vec3 point;
>   Vec3 normal;
> };
> FaceFoot foot(const compile::Program& program, const FaceGeometry& face, const Vec3& p);
>
> }  // namespace fg::query
> ```
<!-- context:end -->

## Connections
- [[Curvature]] - `contains` [EXTRACTED]
- [[CurvatureBy]] - `contains` [EXTRACTED]
- [[FaceFoot]] - `contains` [EXTRACTED]
- [[FaceGeometry]] - `contains` [EXTRACTED]
- [[brepcurvature.h]] - `imports` [EXTRACTED]
- [[checks.h]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[curvature_test.cpp]] - `imports` [EXTRACTED]
- [[dfm.cpp]] - `imports` [EXTRACTED]
- [[evaluator.h]] - `imports` [EXTRACTED]
- [[export.cpp]] - `imports` [EXTRACTED]
- [[patch_id.h]] - `imports` [EXTRACTED]
- [[program.h]] - `imports` [EXTRACTED]
- [[querycurvature.cpp]] - `imports` [EXTRACTED]
- [[string_148]] - `imports` [EXTRACTED]
- [[to_string()_3]] - `contains` [EXTRACTED]
- [[vec.h]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_185