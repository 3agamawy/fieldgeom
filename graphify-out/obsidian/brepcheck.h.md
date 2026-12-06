---
source_file: "include/fieldgeom/brep/check.h"
type: "code"
community: "Community 82"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_82
---

# brep/check.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/brep/check.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/check.h) · 76 lines

Recent commits:

- 2026-12-06 · `4be2b1e8` · step, brep: read hyperbolas and parabolas, read B-spline edge curves as known geometry
- 2026-12-03 · `db82070d` · P1 (in progress): STEP reader, B-rep checks and importer interface

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// Checks on imported B-rep data: is each shell a closed, consistently oriented surface, how many
// handles does it have, and how far apart are the pieces the file says coincide. Nothing here
// repairs anything. A defect is reported and the data stays as the file gave it.
```

> [!abstract]- Full source (76 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // Checks on imported B-rep data: is each shell a closed, consistently oriented surface, how many
> // handles does it have, and how far apart are the pieces the file says coincide. Nothing here
> // repairs anything. A defect is reported and the data stays as the file gave it.
> #pragma once
>
> #include <cstdint>
> #include <vector>
>
> #include "fieldgeom/brep/model.h"
> #include "fieldgeom/core/diagnostic.h"
> #include "fieldgeom/core/vec.h"
>
> namespace fg::brep {
>
> // The point of a curve at parameter t. The conics only: otherwise the origin. A hyperbola is
> // origin + (a (1 + t^2) x + 2 b t y) / (1 - t^2) with t between -1 and 1, which is
> // a cosh(u) x + b sinh(u) y for t = tanh(u / 2). A parabola is origin + f t^2 x + 2 f t y.
> Vec3 point_at(const Curve& c, double t) noexcept;
> // The parameter of the curve point nearest to p. Line: millimetres along it. Circle and ellipse:
> // an angle in (-pi, pi]. Hyperbola and parabola: the parameter of the curve point at the height
> // of p along the frame's y, which is the nearest one when p lies on the curve. Other kinds: 0.
> double parameter_of(const Curve& c, Vec3 p) noexcept;
> // The distance from p to the whole, untrimmed surface. The five exact kinds only: otherwise 0.
> double distance_to(const Surface& s, Vec3 p) noexcept;
>
> struct ShellCheck {
>   std::uint32_t vertices = 0;
>   std::uint32_t edges = 0;
>   std::uint32_t faces = 0;
>   std::uint32_t loops = 0;
>   std::uint32_t pieces = 0;             // groups of faces joined through shared edges
>   std::uint32_t open_loops = 0;         // loops whose edges do not join end to start
>   std::uint32_t boundary_edges = 0;     // used by one loop only: a hole in the shell
>   std::uint32_t nonmanifold_edges = 0;  // used more than twice
>   std::uint32_t misoriented_edges = 0;  // used twice in the same direction
>   std::uint32_t incomplete_faces = 0;   // faces whose boundary could not be read in full
>   bool closed = false;                  // none of the defects above
>   // Number of handles (0 for a ball, 1 for a ring). -1: not defined, because the shell is not
>   // closed or its counts do not describe a closed surface. Each face is taken to be a patch
>   // without handles of its own, which holds whenever every closed surface carries a seam. The
>   // one exception that is recognized is a whole torus without edges.
>   std::int32_t genus = -1;
> };
>
> struct SolidCheck {
>   std::vector<ShellCheck> shells;  // in the order of Solid::shells
>   // The largest gap found, in millimetres: between a vertex and the end of an edge's curve, and
>   // between an edge's curve and the surfaces of the faces that use it. The second is sampled at
>   // 17 points along each edge, and on a B-spline curve at 16 more for each further stretch
>   // between two knots, so it is a lower bound of the true gap.
>   double measured_tolerance = 0.0;
>   // Uses of an edge that could not be measured: its surface is not an exact kind, or its curve
>   // is neither a conic nor a B-spline curve with its data.
>   std::uint32_t unmeasured = 0;
>   std::uint32_t faces_by_kind[kSurfaceKindCount] = {};
>   std::uint32_t edges_by_kind[kCurveKindCount] = {};
> };
>
> struct ModelCheck {
>   std::vector<SolidCheck> solids;  // in the order of Model::solids
>   double measured_tolerance = 0.0;
>   bool has_extent = false;  // false: the model has no vertex
>   Vec3 extent_min;          // the box of the vertices. Curved faces can reach beyond it
>   Vec3 extent_max;
> };
>
> // Checks every solid, sets Shell::closed, and reports what it finds:
> //   brep.open_loop, brep.boundary_edge, brep.nonmanifold_edge, brep.misoriented_edge,
> //   brep.shell_not_closed (errors); brep.euler, brep.shell_in_pieces, brep.face_orientation,
> //   brep.gap (warnings).
> // `stated_tolerance` is what the file claims, in millimetres. Negative: it claims nothing.
> ModelCheck check(Model& model, double stated_tolerance, Diagnostics& diagnostics);
>
> }  // namespace fg::brep
> ```
<!-- context:end -->

## Connections
- [[ModelCheck]] - `contains` [EXTRACTED]
- [[Module brep (fgbrep) neutral B-rep data, topology validation, the face-set kernel]] - `implements` [INFERRED]
- [[ShellCheck]] - `contains` [EXTRACTED]
- [[SolidCheck]] - `contains` [EXTRACTED]
- [[brepcheck.cpp]] - `imports` [EXTRACTED]
- [[brepmodel.h]] - `imports` [EXTRACTED]
- [[brep_support.h]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[curve_edges_test.cpp]] - `imports` [EXTRACTED]
- [[diagnostic.h]] - `imports` [EXTRACTED]
- [[face_set_test.cpp]] - `imports` [EXTRACTED]
- [[importer.h]] - `imports` [EXTRACTED]
- [[kernel_test.cpp]] - `imports` [EXTRACTED]
- [[reader.cpp]] - `imports` [EXTRACTED]
- [[reader_topology.cpp]] - `imports` [EXTRACTED]
- [[real_files_test.cpp]] - `imports` [EXTRACTED]
- [[spline_test.cpp]] - `imports` [EXTRACTED]
- [[tessellate.cpp]] - `imports` [EXTRACTED]
- [[vec.h]] - `imports` [EXTRACTED]
- [[vector_70]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_82