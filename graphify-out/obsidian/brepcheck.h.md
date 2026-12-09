---
source_file: "include/fieldgeom/brep/check.h"
type: "code"
community: "Community 284"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_284
---

# brep/check.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/brep/check.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/check.h) · 110 lines

Recent commits:

- 2026-12-09 · `4d1b40515` · Bound each answer by the gaps of the faces near it (viewer fixes, item 5)
- 2026-12-08 · `835fad907` · Reader: solids that touch themselves, corners written twice and loops written the wrong way round
- 2026-12-06 · `4be2b1e89` · step, brep: read hyperbolas and parabolas, read B-spline edge curves as known geometry
- 2026-12-03 · `db82070d0` · P1 (in progress): STEP reader, B-rep checks and importer interface

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// Checks on imported B-rep data: is each shell a closed, consistently oriented surface, how many
// handles does it have, and how far apart are the pieces the file says coincide. A defect is
// reported and the data stays as the file gave it, with two exceptions, each with a warning: two
// vertices at one place become one, and a loop on a sphere or a torus that runs against every loop
// next to it is turned round.
```

> [!abstract]- Full source (110 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // Checks on imported B-rep data: is each shell a closed, consistently oriented surface, how many
> // handles does it have, and how far apart are the pieces the file says coincide. A defect is
> // reported and the data stays as the file gave it, with two exceptions, each with a warning: two
> // vertices at one place become one, and a loop on a sphere or a torus that runs against every loop
> // next to it is turned round.
> #pragma once
>
> #include <cstddef>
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
>   std::uint32_t nonmanifold_edges = 0;  // used more than twice, and not half each way
>   std::uint32_t misoriented_edges = 0;  // used twice in the same direction
>   std::uint32_t incomplete_faces = 0;   // faces whose boundary could not be read in full
>   bool closed = false;                  // none of the defects above
>   // Used four times or more, half each way: the surface touches itself along the edge. Not a
>   // defect: inside and outside are as clear there as at any other edge.
>   std::uint32_t shared_edges = 0;
>   std::uint32_t turned_loops = 0;  // loops that were turned round (see check)
>   // Number of handles (0 for a ball, 1 for a ring). -1: not defined, because the shell is not
>   // closed, touches itself, or has counts that describe no closed surface. Each face is taken to be
>   // a patch without handles of its own, which holds whenever every closed surface carries a seam.
>   // The one exception that is recognized is a whole torus without edges.
>   std::int32_t genus = -1;
> };
>
> // An edge where the file's curves and surfaces miss each other, and by how much.
> struct Seam {
>   std::uint32_t edge = kNoIndex;  // index into Model::edges
>   // The faces that use it, as indices into Model::faces. The second is kNoIndex when one does.
>   std::uint32_t faces[2] = {kNoIndex, kNoIndex};
>   double gap = 0.0;  // in mm: ModelCheck::edge_gap of the edge
> };
> inline constexpr std::size_t kLoosestSeams = 10;
> // A gap below this is what rounding the file's numbers leaves, and no seam is listed for it.
> inline constexpr double kSeamFloor = 1e-9;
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
>   // The edges of the solid with the largest gaps, largest first, at most kLoosestSeams. Edges
>   // with a gap below kSeamFloor, or that could not be measured, are not listed.
>   std::vector<Seam> loosest;
> };
>
> struct ModelCheck {
>   std::vector<SolidCheck> solids;  // in the order of Model::solids
>   // Per Model::edges: the largest gap measured along the edge, between its curve and the surfaces
>   // of the faces that use it, and between the ends of its curve and its vertices. Infinite when a
>   // use of it could not be measured. 0 for an edge no checked solid uses.
>   std::vector<double> edge_gap;
>   // Per Model::vertices: the largest gap between the vertex and the ends of the curves of its
>   // edges, or the surface of a face it is alone on. Infinite when one of them could not be
>   // measured.
>   std::vector<double> vertex_gap;
>   double measured_tolerance = 0.0;
>   bool has_extent = false;  // false: the model has no vertex
>   Vec3 extent_min;          // the box of the vertices. Curved faces can reach beyond it
>   Vec3 extent_max;
> };
>
> // Checks every solid, sets Shell::closed, and reports what it finds:
> //   brep.open_loop, brep.boundary_edge, brep.nonmanifold_edge, brep.misoriented_edge,
> //   brep.shell_not_closed (errors); brep.coincident_vertices, brep.shared_edge, brep.loop_turned,
> //   brep.euler, brep.shell_in_pieces, brep.face_orientation, brep.gap (warnings).
> // Two vertices at the same place become one in `model` where a loop comes to the one and goes on
> // from the other (brep.coincident_vertices).
> // A loop on a sphere or a torus bounds two pieces of it, and only its direction says which of them
> // is the face. Such a loop is turned round in `model` when every loop that shares an edge with it
> // says the other direction and those lie on surfaces without that choice (brep.loop_turned).
> // `stated_tolerance` is what the file claims, in millimetres. Negative: it claims nothing.
> ModelCheck check(Model& model, double stated_tolerance, Diagnostics& diagnostics);
>
> }  // namespace fg::brep
> ```
<!-- context:end -->

## Connections
- [[ModelCheck]] - `contains` [EXTRACTED]
- [[Module brep (fgbrep) neutral B-rep data, topology validation, the face-set kernel]] - `implements` [INFERRED]
- [[Seam]] - `contains` [EXTRACTED]
- [[ShellCheck]] - `contains` [EXTRACTED]
- [[SolidCheck]] - `contains` [EXTRACTED]
- [[brepcheck.cpp]] - `imports` [EXTRACTED]
- [[brep_support.h]] - `imports` [EXTRACTED]
- [[cstddef]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[curve_edges_test.cpp]] - `imports` [EXTRACTED]
- [[diagnostic.h]] - `imports` [EXTRACTED]
- [[face_set.h]] - `imports` [EXTRACTED]
- [[face_set_test.cpp]] - `imports` [EXTRACTED]
- [[fgfingerprint.cpp]] - `imports` [EXTRACTED]
- [[fingerprint_test.cpp]] - `imports` [EXTRACTED]
- [[fingerprint_text.cpp]] - `imports` [EXTRACTED]
- [[importer.h]] - `imports` [EXTRACTED]
- [[model_31]] - `imports` [EXTRACTED]
- [[reader.cpp]] - `imports` [EXTRACTED]
- [[reader_topology.cpp]] - `imports` [EXTRACTED]
- [[real_files_test.cpp]] - `imports` [EXTRACTED]
- [[shell_test.cpp]] - `imports` [EXTRACTED]
- [[spline_test.cpp]] - `imports` [EXTRACTED]
- [[table.cpp]] - `imports` [EXTRACTED]
- [[tessellate.cpp]] - `imports` [EXTRACTED]
- [[vec.h]] - `imports` [EXTRACTED]
- [[vector_122]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_284