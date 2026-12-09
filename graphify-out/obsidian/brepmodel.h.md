---
source_file: "include/fieldgeom/brep/model.h"
type: "code"
community: "Community 284"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_284
---

# brep/model.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/brep/model.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/model.h) · 209 lines

Recent commits:

- 2026-12-08 · `596a825f1` · Freeform faces: B-spline surfaces and surfaces of revolution and extrusion get exact-bound distances
- 2026-12-06 · `72672e9dc` · brep: curve kernel for B-spline, hyperbola and parabola edges
- 2026-12-05 · `83f8c787e` · step reader: a B-spline surface keeps the box of its control points
- 2026-12-03 · `2e072c142` · P1: B-spline edge curves read as data, edges as polylines, extents
- 2026-12-03 · `d081c52d2` · P1.1: core types, B-rep data model, byte sources

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// Neutral boundary-representation data: what an importer hands to the engine. It is read-only
// data. Nothing here models, heals or edits a B-rep. This module knows nothing about STEP, and
// the STEP reader knows nothing about fields.
//
// Conventions, all in millimetres and radians, in the part's own frame:
//   Surface normals. Plane: frame z. Cylinder, cone, sphere, torus: away from the axis, the
//   centre, or the tube's centre circle. A face's normal is its surface's normal when
//   `same_sense` is true and the opposite otherwise, and it points out of the solid's material.
//   Loops run with the face on their left when seen from the side the face normal points to.
//   Curves. Line: origin + t * x, t in mm. Circle: origin + r (cos t * x + sin t * y).
//   Ellipse: origin + a cos t * x + b sin t * y.
//   Hyperbola: origin + a cosh(u) * x + b sinh(u) * y, the branch on the side of +x. Its
//   parameter here is t = tanh(u / 2), between -1 and 1: the point is
//   origin + (a (1 + t^2) * x + 2 b t * y) / (1 - t^2), which needs no hyperbolic function.
//   Parabola: origin + f t^2 * x + 2 f t * y, with f the distance from the vertex to the focus.
//   Surfaces, with (c, s) the cosine and sine of the angle around frame z:
//     Cylinder  origin + r (c x + s y) + v z
//     Cone      origin + (r + v tan(a)) (c x + s y) + v z      r >= 0, 0 < a < pi/2
//     Sphere    origin + r cos(v) (c x + s y) + r sin(v) z
//     Torus     origin + (R + r cos(v)) (c x + s y) + r sin(v) z   R > r > 0
```

> [!abstract]- Full source (209 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // Neutral boundary-representation data: what an importer hands to the engine. It is read-only
> // data. Nothing here models, heals or edits a B-rep. This module knows nothing about STEP, and
> // the STEP reader knows nothing about fields.
> //
> // Conventions, all in millimetres and radians, in the part's own frame:
> //   Surface normals. Plane: frame z. Cylinder, cone, sphere, torus: away from the axis, the
> //   centre, or the tube's centre circle. A face's normal is its surface's normal when
> //   `same_sense` is true and the opposite otherwise, and it points out of the solid's material.
> //   Loops run with the face on their left when seen from the side the face normal points to.
> //   Curves. Line: origin + t * x, t in mm. Circle: origin + r (cos t * x + sin t * y).
> //   Ellipse: origin + a cos t * x + b sin t * y.
> //   Hyperbola: origin + a cosh(u) * x + b sinh(u) * y, the branch on the side of +x. Its
> //   parameter here is t = tanh(u / 2), between -1 and 1: the point is
> //   origin + (a (1 + t^2) * x + 2 b t * y) / (1 - t^2), which needs no hyperbolic function.
> //   Parabola: origin + f t^2 * x + 2 f t * y, with f the distance from the vertex to the focus.
> //   Surfaces, with (c, s) the cosine and sine of the angle around frame z:
> //     Cylinder  origin + r (c x + s y) + v z
> //     Cone      origin + (r + v tan(a)) (c x + s y) + v z      r >= 0, 0 < a < pi/2
> //     Sphere    origin + r cos(v) (c x + s y) + r sin(v) z
> //     Torus     origin + (R + r cos(v)) (c x + s y) + r sin(v) z   R > r > 0
> #pragma once
>
> #include <array>
> #include <cstdint>
> #include <limits>
> #include <string>
> #include <vector>
>
> #include "fieldgeom/core/diagnostic.h"
> #include "fieldgeom/core/ivec.h"
> #include "fieldgeom/core/vec.h"
>
> namespace fg::brep {
>
> inline constexpr std::uint32_t kNoIndex = std::numeric_limits<std::uint32_t>::max();
>
> enum class SurfaceKind : std::uint8_t {
>   Plane,
>   Cylinder,
>   Cone,
>   Sphere,
>   Torus,  // these five are exact
>   BSpline,
>   Revolution,
>   Extrusion,   // these three are evaluated as patches (brep/patch.h)
>   Unsupported  // anything else, or one of the above with invalid values
> };
> inline constexpr int kSurfaceKindCount = 9;
>
> // The numbers are part of a solid's content id, so a new kind is added at the end.
> enum class CurveKind : std::uint8_t {
>   Line = 0,
>   Circle = 1,
>   Ellipse = 2,      // these three have a closed form
>   BSpline = 3,      // evaluated as pieces (brep/bezier.h) when its numbers could be read
>   Unsupported = 4,  // anything else, or one of the others with invalid values
>   Hyperbola = 5,    // these two are evaluated as one piece each
>   Parabola = 6
> };
> inline constexpr int kCurveKindCount = 7;
> // The order in which reports list the kinds.
> inline constexpr CurveKind kCurveKindOrder[kCurveKindCount] = {
>     CurveKind::Line,     CurveKind::Circle,  CurveKind::Ellipse,    CurveKind::Hyperbola,
>     CurveKind::Parabola, CurveKind::BSpline, CurveKind::Unsupported};
>
> const char* to_string(SurfaceKind k) noexcept;
> const char* to_string(CurveKind k) noexcept;
> constexpr bool is_exact(SurfaceKind k) noexcept { return k <= SurfaceKind::Torus; }
> // Line, circle or ellipse: a curve with a closed form.
> constexpr bool is_exact(CurveKind k) noexcept { return k <= CurveKind::Ellipse; }
> // A curve whose frame and numbers say where it runs: the three above, hyperbola and parabola.
> constexpr bool is_conic(CurveKind k) noexcept {
>   return k <= CurveKind::Ellipse || k == CurveKind::Hyperbola || k == CurveKind::Parabola;
> }
>
> struct Surface {
>   SurfaceKind kind = SurfaceKind::Unsupported;
>   Frame3 frame;
>   // Cylinder, sphere: {r}. Cone: {r, half angle}. Torus: {R, r}.
>   std::array<double, 4> params{};
>   // BSpline: index into Model::spline_surfaces, or kNoIndex when its data could not be read.
>   std::uint32_t spline = kNoIndex;
>   // Revolution, Extrusion: the curve that is swept, an index into Model::curves. A revolution
>   // turns it about the frame's z axis, and its normal is (the way it turns) x (the way the curve
>   // runs). An extrusion moves it along the frame's z, and its normal is (the way the curve runs)
>   // x z.
>   std::uint32_t curve = kNoIndex;
>   SourceRef source;
>   // For a B-spline surface: a box that holds the whole surface, when the importer could establish
>   // one. It lies inside the box of its control points as long as every weight is positive. It is
>   // what is left of a face that cannot be evaluated: without a box nothing says how far it reaches.
>   bool boxed = false;
>   Box3 box;
> };
>
> // A B-spline surface. Its control points are written row after row: u grows from row to row, and
> // v within a row. `weights` is empty for a polynomial surface.
> struct BSplineSurface {
>   std::uint32_t degree_u = 1;
>   std::uint32_t degree_v = 1;
>   std::uint32_t rows = 0;
>   std::vector<Vec3> points;
>   std::vector<double> weights;
>   std::vector<double> knots_u;  // rows + degree_u + 1 of them, not decreasing
>   std::vector<double> knots_v;
> };
> // The highest degree a freeform surface may have, in u and in v, for its faces to be evaluated.
> inline constexpr int kMaxSurfaceDegree = 16;
>
> struct Curve {
>   CurveKind kind = CurveKind::Unsupported;
>   Frame3 frame;
>   // Circle: {r}. Ellipse: {a, b}. Hyperbola: {a, b}. Parabola: {f}.
>   std::array<double, 2> params{};
>   // BSpline: index into Model::splines, or kNoIndex when its data could not be read.
>   std::uint32_t spline = kNoIndex;
>   SourceRef source;
> };
>
> // A B-spline curve: `points.size() + degree + 1` knots, not decreasing. It runs over
> // [knots[degree], knots[points.size()]]. `weights` is empty for a polynomial curve.
> struct BSplineCurve {
>   std::uint32_t degree = 1;
>   std::vector<Vec3> points;
>   std::vector<double> weights;
>   std::vector<double> knots;
> };
> // The highest degree a B-spline curve may have for its edges to be evaluated.
> inline constexpr std::uint32_t kMaxCurveDegree = 16;
>
> struct Vertex {
>   Vec3 point;
>   SourceRef source;
> };
>
> // An edge runs from v0 to v1. On its curve it runs from parameter t0 to t1: upwards when
> // `same_sense` is true and downwards otherwise. A closed edge has v0 == v1 and covers one whole
> // period. On a B-spline curve with data, t0 and t1 are the parameters nearest to the two
> // vertices, and an edge that passes the point where a closed curve starts has t1 on the far side
> // of t0. On a hyperbola and a parabola t0 < t1 exactly when `same_sense` is true. For other
> // curves, t0 and t1 are 0.
> struct Edge {
>   std::uint32_t curve = kNoIndex;
>   std::uint32_t v0 = kNoIndex;
>   std::uint32_t v1 = kNoIndex;
>   double t0 = 0.0;
>   double t1 = 0.0;
>   bool same_sense = true;
>   SourceRef source;
> };
>
> // One use of an edge by a loop.
> struct CoEdge {
>   std::uint32_t edge = kNoIndex;
>   bool reversed = false;  // the loop runs the edge from v1 to v0
> };
>
> // A loop is either a cycle of edges or, when `coedges` is empty, a single vertex (the pole of a
> // sphere, the apex of a cone).
> struct Loop {
>   std::vector<CoEdge> coedges;
>   std::uint32_t vertex = kNoIndex;
> };
>
> struct Face {
>   std::uint32_t surface = kNoIndex;
>   bool same_sense = true;
>   std::vector<Loop> loops;
>   bool complete = true;  // false: part of its boundary could not be read
>   std::string name;
>   SourceRef source;
> };
>
> struct Shell {
>   std::vector<std::uint32_t> faces;
>   bool closed = false;   // set by the topology check
>   bool is_void = false;  // bounds a cavity inside the solid
>   SourceRef source;
> };
>
> struct Solid {
>   std::vector<Shell> shells;  // the outer shell first
>   std::string name;
>   SourceRef source;
> };
>
> // One part.
> struct Model {
>   std::vector<Surface> surfaces;
>   std::vector<Curve> curves;
>   std::vector<BSplineCurve> splines;
>   std::vector<BSplineSurface> spline_surfaces;
>   std::vector<Vertex> vertices;
>   std::vector<Edge> edges;
>   std::vector<Face> faces;
>   std::vector<Solid> solids;
> };
>
> // True for a B-spline surface, a surface of revolution or one of extrusion whose data were read and
> // whose degrees are in range.
> bool is_freeform(const Model& m, const Surface& s) noexcept;
> // True when the face can be evaluated: an exact or a freeform surface, a complete boundary, and on
> // every edge a line, a conic or a B-spline curve with its data and a degree up to 16. A freeform
> // face can still turn out not to fit its boundary when its solid is prepared.
> bool is_exact(const Model& m, const Face& f) noexcept;
>
> }  // namespace fg::brep
> ```
<!-- context:end -->

## Connections
- [[Array_12]] - `imports` [EXTRACTED]
- [[BSplineCurve]] - `contains` [EXTRACTED]
- [[BSplineSurface]] - `contains` [EXTRACTED]
- [[CoEdge]] - `contains` [EXTRACTED]
- [[Curve_1]] - `contains` [EXTRACTED]
- [[CurveKind]] - `contains` [EXTRACTED]
- [[Edge_1]] - `contains` [EXTRACTED]
- [[Face]] - `contains` [EXTRACTED]
- [[Loop]] - `contains` [EXTRACTED]
- [[Model]] - `contains` [EXTRACTED]
- [[Module brep (fgbrep) neutral B-rep data, topology validation, the face-set kernel]] - `implements` [INFERRED]
- [[Shell]] - `contains` [EXTRACTED]
- [[Solid]] - `contains` [EXTRACTED]
- [[Surface]] - `contains` [EXTRACTED]
- [[SurfaceKind]] - `contains` [EXTRACTED]
- [[Vertex]] - `contains` [EXTRACTED]
- [[bezier.h]] - `imports` [EXTRACTED]
- [[brepcheck.h]] - `imports` [EXTRACTED]
- [[brepfingerprint.h]] - `imports` [EXTRACTED]
- [[brepmodel.cpp]] - `imports` [EXTRACTED]
- [[brep_support.h]] - `imports` [EXTRACTED]
- [[core_test.cpp]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[curves.h]] - `imports` [EXTRACTED]
- [[diagnostic.h]] - `imports` [EXTRACTED]
- [[face_set.h]] - `imports` [EXTRACTED]
- [[face_set_data.h]] - `imports` [EXTRACTED]
- [[importer.h]] - `imports` [EXTRACTED]
- [[is_conic()]] - `contains` [EXTRACTED]
- [[is_exact()]] - `contains` [EXTRACTED]
- [[ivec.h]] - `imports` [EXTRACTED]
- [[kernel.h]] - `imports` [EXTRACTED]
- [[limits_1]] - `imports` [EXTRACTED]
- [[patch.h]] - `imports` [EXTRACTED]
- [[probe.cpp]] - `imports` [EXTRACTED]
- [[reader_impl.h]] - `imports` [EXTRACTED]
- [[reader_test.cpp]] - `imports` [EXTRACTED]
- [[spline_test.cpp]] - `imports` [EXTRACTED]
- [[string_111]] - `imports` [EXTRACTED]
- [[table.h]] - `imports` [EXTRACTED]
- [[tessellate.h]] - `imports` [EXTRACTED]
- [[vec.h]] - `imports` [EXTRACTED]
- [[vector_117]] - `imports` [EXTRACTED]
- [[view_slices.cpp]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_284