---
source_file: "src/boundary/curves.h"
type: "code"
community: "Community 344"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_344
---

# curves.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/boundary/curves.h](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/curves.h) · 80 lines

Recent commits:

- 2026-12-07 · `eea70728e` · Boundary: the faces, edges and corners of a designed part

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// The whole surfaces that the pieces of a design are made of, the curves where two of them meet,
// and where such a curve passes through a third. Internal to src/boundary.
```

> [!abstract]- Full source (80 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // The whole surfaces that the pieces of a design are made of, the curves where two of them meet,
> // and where such a curve passes through a third. Internal to src/boundary.
> #pragma once
>
> #include <cstdint>
> #include <string>
> #include <vector>
>
> #include "fieldgeom/brep/model.h"
> #include "fieldgeom/core/ivec.h"
> #include "fieldgeom/core/vec.h"
>
> namespace fg::boundary {
>
> // Two numbers that differ by less than this are meant to be the same.
> inline constexpr double kSame = 1e-9;
> // How far a fitted curve may be from the two surfaces it stands for.
> inline constexpr double kFit = 1e-6;
> inline constexpr double kTurn = 6.283185307179586;
>
> // Thrown where the numbers cannot tell. Caught in build(), which then gives no table.
> struct Refused {
>   std::string why;
> };
> std::string place(const Vec3& p);
>
> // A whole, untrimmed surface.
> struct Carrier {
>   brep::SurfaceKind kind = brep::SurfaceKind::Plane;
>   Frame3 f;          // as brep::Surface has it. A cone's radius grows along z
>   double r = 0.0;    // cylinder, sphere: the radius. Cone: at the origin. Torus: the tube
>   double big = 0.0;  // torus: the radius of the tube's centre circle
>   double k = 0.0;    // cone: how much the radius grows per mm along z
> };
> // Zero on the surface, above 0 on the side its normal points to, and changing by at most 1 per mm.
> double value(const Carrier& c, const Vec3& p);
> Vec3 normal(const Carrier& c, const Vec3& p);
> // The smallest radius of curvature around p. Very large for a plane.
> double roundness(const Carrier& c, const Vec3& p);
> // The same surface? `sign` is then -1 when the two normals point opposite ways.
> bool same(const Carrier& a, const Carrier& b, double& sign);
> Vec3 unit(const Vec3& v);
> Frame3 frame_about(const Vec3& origin, const Vec3& z);
>
> struct Curve {
>   brep::CurveKind kind = brep::CurveKind::Line;  // line, circle, ellipse, or B-spline when fitted
>   Frame3 f;
>   double a = 0.0;
>   double b = 0.0;
>   double lo = 0.0;  // the stretch of the parameter that matters
>   double hi = kTurn;
>   bool closed = true;
>   // Fitted: cubic Bezier pieces, four points each and the last shared with the next. Piece i runs
>   // over the parameters i to i + 1.
>   std::vector<Vec3> bezier;
>   std::vector<std::uint32_t> on;  // the surfaces that hold the curve
>
>   Vec3 at(double t) const;
>   Vec3 along(double t) const;  // the derivative
>   double speed() const;        // the length of the derivative is at most this
>   double radius() const;       // the smallest radius of curvature, roughly
> };
>
> // Adds every curve in which the two surfaces meet or touch inside the box.
> void meet(const Carrier& a, const Carrier& b, const Box3& where, std::vector<Curve>& out);
>
> // The point of all three surfaces near p. False when there is none close by.
> bool common_point(const Carrier& a, const Carrier& b, const Carrier& c, Vec3& p);
>
> struct Split {
>   double t = 0.0;
>   double slope = 0.0;  // how steeply the curve passes through, 0 to 1
> };
> // Every place between lo and hi where the curve passes through the surface. A place where it only
> // touches is left out: on both sides of it the curve is on the same side of the surface.
> void crossings(const Curve& k, double lo, double hi, const Carrier& c, std::vector<Split>& out);
>
> }  // namespace fg::boundary
> ```
<!-- context:end -->

## Connections
- [[Carrier]] - `contains` [EXTRACTED]
- [[Curve]] - `contains` [EXTRACTED]
- [[Refused]] - `contains` [EXTRACTED]
- [[Split]] - `contains` [EXTRACTED]
- [[brepmodel.h]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[curves.cpp]] - `imports` [EXTRACTED]
- [[ivec.h]] - `imports` [EXTRACTED]
- [[string_114]] - `imports` [EXTRACTED]
- [[table.cpp]] - `imports` [EXTRACTED]
- [[vec.h]] - `imports` [EXTRACTED]
- [[vector_124]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_344