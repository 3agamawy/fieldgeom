---
source_file: "include/fieldgeom/brep/bezier.h"
type: "code"
community: "Community 185"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_185
---

# bezier.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/brep/bezier.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/bezier.h) · 105 lines

Recent commits:

- 2026-12-07 · `7026b5db9` · bezier: an ellipse as rational pieces, and short arcs with a proven distance from the curve
- 2026-12-06 · `1f6297236` · brep: count crossings with curve edges piece by piece
- 2026-12-06 · `9137e9217` · brep: faces with B-spline, hyperbola or parabola edges are evaluated
- 2026-12-06 · `72672e9dc` · brep: curve kernel for B-spline, hyperbola and parabola edges

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// Edges whose curve is a B-spline, a hyperbola or a parabola. The stretch of the curve that an
// edge covers is cut into pieces, and each piece is a polynomial, or a quotient of polynomials,
// written with its control points (a Bezier piece). The pieces say exactly what the model's
// numbers say: every control point is a small box that contains the exact one. On a piece, the
// nearest point and the crossings with a plane are roots of a polynomial, and those are enclosed
// with certainty.
//
// As in kernel.h, only add, subtract, multiply, divide and square root are used, so results are
// the same on every platform.
```

> [!abstract]- Full source (105 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // Edges whose curve is a B-spline, a hyperbola or a parabola. The stretch of the curve that an
> // edge covers is cut into pieces, and each piece is a polynomial, or a quotient of polynomials,
> // written with its control points (a Bezier piece). The pieces say exactly what the model's
> // numbers say: every control point is a small box that contains the exact one. On a piece, the
> // nearest point and the crossings with a plane are roots of a polynomial, and those are enclosed
> // with certainty.
> //
> // As in kernel.h, only add, subtract, multiply, divide and square root are used, so results are
> // the same on every platform.
> #pragma once
>
> #include <cstdint>
> #include <vector>
>
> #include "fieldgeom/brep/kernel.h"
> #include "fieldgeom/brep/model.h"
> #include "fieldgeom/core/interval.h"
> #include "fieldgeom/core/ivec.h"
> #include "fieldgeom/core/vec.h"
>
> namespace fg::brep {
>
> struct Piece {
>   std::uint32_t first = 0;  // its control points are number first to first + degree
>   std::uint32_t degree = 1;
>   bool rational = false;  // false: every weight is exactly 1
>   Box3 box;               // contains the piece
> };
>
> // A stretch of a curve as pieces joined end to end, in the direction the parameter grows.
> struct PieceCurve {
>   std::vector<IVec3> xyz;   // the control points, each multiplied by its weight
>   std::vector<Interval> w;  // the weights, all positive
>   std::vector<Piece> pieces;
>   Box3 box;  // contains all of it
> };
>
> // Each of these appends a stretch to `out` and returns nullptr. When the stretch cannot be read
> // it returns the reason instead, as words that finish the sentence "an edge of it ...", and
> // leaves `out` as it was.
> //
> // A B-spline curve from parameter t0 up to t1, t0 < t1, both in the curve's range.
> const char* add_spline(const BSplineCurve& c, double t0, double t1, PieceCurve& out);
> // The hyperbola origin + a cosh(u) x + b sinh(u) y between s0 < s1, where s = tanh(u / 2).
> const char* add_hyperbola(const Frame3& f, double a, double b, double s0, double s1,
>                           PieceCurve& out);
> // The parabola origin + focal u^2 x + 2 focal u y between u0 < u1.
> const char* add_parabola(const Frame3& f, double focal, double u0, double u1, PieceCurve& out);
> // A stretch of an ellipse or a circle, in pieces of at most a quarter turn.
> const char* add_ellipse(const Stretch& st, PieceCurve& out);
> // The stretch that an edge of a model covers on its B-spline, hyperbola or parabola.
> const char* pieces_of(const Model& m, const Edge& e, PieceCurve& out);
> // Do the curve's numbers describe a curve, whatever its degree? Such a curve stays inside the
> // hull of its control points, also when its degree is above the highest that is evaluated.
> bool inside_its_points(const BSplineCurve& c);
>
> // The point of piece number `piece` at t in [0, 1], for every t in the interval.
> IVec3 point_at(const PieceCurve& c, std::uint32_t piece, const Interval& t);
> // The two ends of the stretch.
> IVec3 start_of(const PieceCurve& c);
> IVec3 end_of(const PieceCurve& c);
> // The way the curve runs at its start or at its end, as a unit vector. The zero vector when
> // the curve has no direction there.
> Vec3 travel_at(const PieceCurve& c, bool at_end);
>
> // What a caller may ask for besides the nearest point.
> struct PieceTangent {
>   IVec3 way;  // the way the curve runs at the nearest point. Not a unit vector
>   // The nearest point lies strictly inside one piece, and no other place of the stretch may be
>   // as near. Only then is `way` set.
>   bool only = false;
> };
> // The point of the stretch nearest to p. A joint between two pieces counts as inside.
> Nearest nearest_on(const PieceCurve& c, const Vec3& p, PieceTangent* tangent = nullptr);
>
> struct Crossing {
>   IVec3 at;  // contains the place
>   // Exactly one crossing lies there, strictly inside a piece, and the curve passes through the
>   // plane. Otherwise the place may hold any number of crossings, or none.
>   bool certain = false;
>   std::uint32_t piece = 0;  // the piece it was found on
> };
> // Where the stretch meets the plane through `a` with normal `m`: places that together contain
> // every point of the stretch that lies in the plane.
> void crossings(const PieceCurve& c, const IVec3& a, const IVec3& m, std::vector<Crossing>& out);
>
> // A short part of a curve, and the straight segment or the circular arc that can stand in for it.
> struct ShortArc {
>   Vec3 from;  // the ends of the part, and of what stands in for it
>   Vec3 to;
>   // Proven: every point of the part has a point of the segment or arc within this distance, and
>   // the other way round. Infinite when nothing is proven.
>   double off = 0.0;
>   double turn = 0.0;  // the part never runs at more than this angle to the way from `from` to `to`
>   double radius = 0.0;  // 0: a segment
>   Vec3 centre;
>   Vec3 axis;  // the arc runs counterclockwise about it, through at most a sixth of a turn
>   Box3 box;   // contains the part
> };
> // For the part of one piece between t0 and t1. A segment when that is at most `enough` off.
> ShortArc short_arc(const PieceCurve& c, std::uint32_t piece, double t0, double t1, double enough);
>
> }  // namespace fg::brep
> ```
<!-- context:end -->

## Connections
- [[As built in part 2d edges on B-spline curves, hyperbolas and parabolas; a crossing counts only when it is certain; known places on spheres and tori come from the nearest boundary point; three_0fa2389e]] - `rationale_for` [INFERRED]
- [[Crossing]] - `contains` [EXTRACTED]
- [[E1 an edge on a B-spline curve, hyperbola or parabola is held as Bezier pieces whose control points are small boxes round the exact ones; nothing is fitted]] - `rationale_for` [INFERRED]
- [[Piece]] - `contains` [EXTRACTED]
- [[PieceCurve]] - `contains` [EXTRACTED]
- [[PieceTangent]] - `contains` [EXTRACTED]
- [[ShortArc]] - `contains` [EXTRACTED]
- [[bezier.cpp]] - `imports` [EXTRACTED]
- [[bezier_test.cpp]] - `imports` [EXTRACTED]
- [[brepmodel.h]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[face_set_data.h]] - `imports` [EXTRACTED]
- [[interval.h]] - `imports` [EXTRACTED]
- [[ivec.h]] - `imports` [EXTRACTED]
- [[kernel.h]] - `imports` [EXTRACTED]
- [[vec.h]] - `imports` [EXTRACTED]
- [[vector_129]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_185