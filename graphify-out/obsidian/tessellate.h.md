---
source_file: "include/fieldgeom/brep/tessellate.h"
type: "code"
community: "Community 185"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_185
---

# tessellate.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/brep/tessellate.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/tessellate.h) · 75 lines

Recent commits:

- 2026-12-06 · `4be2b1e89` · step, brep: read hyperbolas and parabolas, read B-spline edge curves as known geometry
- 2026-12-05 · `4b9f58050` · brep: a cone face that holds its apex with nothing there reaches the apex
- 2026-12-03 · `936aa5bdc` · P1: exact boxes along arcs, saved views are not placements, census kinds
- 2026-12-03 · `2e072c142` · P1: B-spline edge curves read as data, edges as polylines, extents

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// Edges as polylines, for drawing and for measuring how far a model reaches. Nothing here is
// used to evaluate fields.
```

> [!abstract]- Full source (75 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // Edges as polylines, for drawing and for measuring how far a model reaches. Nothing here is
> // used to evaluate fields.
> #pragma once
>
> #include <vector>
>
> #include "fieldgeom/brep/model.h"
> #include "fieldgeom/core/vec.h"
>
> namespace fg::brep {
>
> // The point of a B-spline curve at parameter t, with t brought into the curve's range. The
> // origin when the curve's data do not fit together or its degree is above 32.
> Vec3 point_at(const BSplineCurve& c, double t) noexcept;
> // The parameter of the curve point nearest to p, to about 1e-9 of the curve's range when p lies
> // on the curve. An end of the curve is returned exactly when no other point is nearer, and of
> // the two ends of a closed curve the first.
> double parameter_of(const BSplineCurve& c, Vec3 p) noexcept;
> // True when the curve ends where it starts, within 1e-7 of its size.
> bool is_closed(const BSplineCurve& c) noexcept;
>
> // The point of an edge's curve at parameter t. A conic by its formula. A B-spline curve by its
> // data, where a parameter beyond the curve's range continues from the curve's other end, as on
> // an edge that passes the place where a closed curve starts. False when the curve has neither.
> bool point_on(const Model& m, const Edge& e, double t, Vec3& out) noexcept;
> // How many equal steps along the edge show its shape: 16, and for a B-spline curve 16 for each
> // stretch between two knots, 4096 at most. 0 when point_on() is false.
> int steps_along(const Model& m, const Edge& e) noexcept;
>
> // Appends the points of an edge, from its start to its end, at least two of them, so that the
> // curve stays within `chord_tolerance` (mm) of the polyline. For lines, circles and ellipses
> // that is a bound. For a B-spline curve, a hyperbola and a parabola it is checked at three
> // places inside every piece, which is a measurement and no proof, and a stretch between two
> // knots, or a whole hyperbola or parabola edge, gets at most 4096 pieces.
> // Returns false, appending nothing, when the edge's curve cannot be evaluated: its kind is not
> // drawn, its data are missing, or its points are not finite.
> bool edge_polyline(const Model& m, const Edge& e, double chord_tolerance, std::vector<Vec3>& out);
>
> struct Extent {
>   bool valid = false;
>   Vec3 min;
>   Vec3 max;
>   // Faces that can reach beyond their edges and vertices: on spheres, tori and surfaces that
>   // are not exact. When this is not zero the box may be too small.
>   std::uint32_t faces_beyond_edges = 0;
>   std::uint32_t edges_not_measured = 0;  // their curve cannot be evaluated: vertices only
> };
>
> // What decides how far a solid reaches, kept so that the solid can be measured again wherever
> // an assembly places it.
> struct Reach {
>   struct Arc {  // an edge on a circle or an ellipse: frame.origin + a cos t x + b sin t y
>     Frame3 frame;
>     double a = 0.0, b = 0.0, t0 = 0.0, t1 = 0.0;
>   };
>   // Vertices, the ends of line edges, the polylines of B-spline edges, and the apex of a cone
>   // face that has it inside with no vertex there.
>   std::vector<Vec3> points;
>   std::vector<Arc> arcs;
>   std::uint32_t faces_beyond_edges = 0;
>   std::uint32_t edges_not_measured = 0;
> };
> Reach reach_of(const Model& m, const Solid& s, double chord_tolerance);
>
> // The box of the vertices and edges of one solid, after `placement` moved it. Exact along
> // lines, circles and ellipses. Along a B-spline, hyperbola or parabola edge the box can be too
> // small by the chord tolerance, and is never too large.
> Extent extent_of(const Reach& r, const Transform& placement);
> // The same in the solid's own frame.
> Extent extent_of(const Model& m, const Solid& s, double chord_tolerance);
> void merge(Extent& into, const Extent& other);
>
> }  // namespace fg::brep
> ```
<!-- context:end -->

## Connections
- [[Extent]] - `contains` [EXTRACTED]
- [[Reach]] - `contains` [EXTRACTED]
- [[brepcheck.cpp]] - `imports` [EXTRACTED]
- [[brepmodel.h]] - `imports` [EXTRACTED]
- [[brep_support.h]] - `imports` [EXTRACTED]
- [[face.cpp]] - `imports` [EXTRACTED]
- [[face_set_build.cpp]] - `imports` [EXTRACTED]
- [[patch.cpp]] - `imports` [EXTRACTED]
- [[reader_fuzz_test.cpp]] - `imports` [EXTRACTED]
- [[reader_test.cpp]] - `imports` [EXTRACTED]
- [[reader_topology.cpp]] - `imports` [EXTRACTED]
- [[real_files_test.cpp]] - `imports` [EXTRACTED]
- [[report.h]] - `imports` [EXTRACTED]
- [[report_test.cpp]] - `imports` [EXTRACTED]
- [[spline_test.cpp]] - `imports` [EXTRACTED]
- [[tessellate.cpp]] - `imports` [EXTRACTED]
- [[vec.h]] - `imports` [EXTRACTED]
- [[vector_155]] - `imports` [EXTRACTED]
- [[view.cpp]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_185