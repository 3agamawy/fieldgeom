---
source_file: "src/brep/tessellate.cpp"
type: "code"
community: "Community 55"
location: "L279"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_55
---

# edge_polyline()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[tessellate.cpp]] · [src/brep/tessellate.cpp:279](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/tessellate.cpp:279)

```cpp
bool edge_polyline(const Model& m, const Edge& e, double tol, std::vector<Vec3>& out) {
  if (e.curve >= m.curves.size() || !(tol > 0.0)) return false;
  if (!std::isfinite(e.t0) || !std::isfinite(e.t1)) return false;
  const Curve& c = m.curves[e.curve];
  switch (c.kind) {
    case CurveKind::Line:
      out.push_back(point_at(c, e.t0));
      out.push_back(point_at(c, e.t1));
      return true;
    case CurveKind::Circle:
    case CurveKind::Ellipse: {
      // A chord over the angle a of a circle of radius r misses it by r (1 - cos(a / 2)). An
      // ellipse bends at most like the circle of its larger radius. No piece covers more than
      // a twelfth of a turn, so that a circle smaller than the tolerance stays round.
      const double r = std::max(c.params[0], c.kind == CurveKind::Ellipse ? c.params[1] : 0.0);
      const double sweep = std::fabs(e.t1 - e.t0);
      const double angle = tol < r ? 2.0 * std::acos(1.0 - tol / r) : kPi / 6;
      const double wanted = std::ceil(sweep / std::min(angle, kPi / 6));
      const int pieces = static_cast<int>(std::clamp(wanted, 1.0, double{kMaxPieces}));
      for (int i = 0; i < pieces; ++i)
        out.push_back(point_at(c, e.t0 + (e.t1 - e.t0) * i / pieces));
      out.push_back(point_at(c, e.t1));
      return true;
    }
    case CurveKind::BSpline:
      if (c.spline >= m.splines.size() || !usable(m.splines[c.spline])) return false;
      return spline_polyline(m.splines[c.spline], e, tol, out);
    case CurveKind::Hyperbola:
    case CurveKind::Parabola:
      return conic_polyline(c, e, tol, out);
    default:
      return false;
  }
}
```
<!-- context:end -->

## Connections
- [[Edge_19]] - `references` [EXTRACTED]
- [[Model_36]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[conic_polyline()]] - `calls` [EXTRACTED]
- [[holds_apex()]] - `calls` [EXTRACTED]
- [[point_at()_3]] - `calls` [EXTRACTED]
- [[reach_of()_1]] - `calls` [EXTRACTED]
- [[spline_polyline()]] - `calls` [EXTRACTED]
- [[tessellate.cpp]] - `contains` [EXTRACTED]
- [[usable()_1]] - `calls` [EXTRACTED]
- [[vector_134]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_55