---
source_file: "src/brep/fingerprint_text.cpp"
type: "code"
community: "Community 243"
location: "L106"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_243
---

# edge_text()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[fingerprint_text.cpp]] · [src/brep/fingerprint_text.cpp:106](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint_text.cpp:106)

```cpp
std::string edge_text(const Model& m, const Edge& e) {
  const auto corner = [&](std::uint32_t v) {
    return " V" + std::to_string(v < m.vertices.size() ? v + 1 : 0);
  };
  const std::string ends = corner(e.v0) + corner(e.v1);
  if (e.curve >= m.curves.size() || !has_data(m, m.curves[e.curve])) return "?" + ends;
  const Curve& c = m.curves[e.curve];
  // The frame is turned over when the edge runs against its curve.
  const std::string o = " o=" + place(c.frame.origin);
  const std::string z = " z=" + way((e.same_sense ? 1.0 : -1.0) * c.frame.z);
  const std::string axes = o + " x=" + way(c.frame.x) + z;
  switch (c.kind) {
    case CurveKind::Line:
      return "line" + ends;
    case CurveKind::Circle:
      return "circle" + o + z + " r=" + mm(c.params[0]) + ends;
    case CurveKind::Ellipse: {
      // An ellipse is the same with x and with -x. One of the two is written, whichever the file
      // chose: the one whose first coordinate that is not zero is positive (step #4).
      Vec3 x = c.frame.x;
      for (const double v : {x.x, x.y, x.z}) {
        if (std::fabs(v) <= 1e-9) continue;
        if (v < 0.0) x = -1.0 * x;
        break;
      }
      return "ellipse" + o + " x=" + way(x) + z + " a=" + mm(c.params[0]) +
             " b=" + mm(c.params[1]) + ends;
    }
    case CurveKind::Hyperbola:
      return "hyperbola" + axes + " a=" + mm(c.params[0]) + " b=" + mm(c.params[1]) + ends;
    case CurveKind::Parabola:
      return "parabola" + axes + " f=" + mm(c.params[0]) + ends;
    default:
      break;
  }
  const BSplineCurve& b = m.splines[c.spline];
  return "spline degree=" + std::to_string(b.degree) + " t=" + plain({e.t0, e.t1}) +
         spline_numbers(b.knots, b.weights, b.points) + ends;
}
```
<!-- context:end -->

## Connections
- [[Edge_13]] - `references` [EXTRACTED]
- [[Model_23]] - `references` [EXTRACTED]
- [[equation_text()]] - `calls` [EXTRACTED]
- [[fingerprint_text.cpp]] - `contains` [EXTRACTED]
- [[has_data()]] - `calls` [INFERRED]
- [[mm()]] - `calls` [EXTRACTED]
- [[place()_1]] - `calls` [EXTRACTED]
- [[plain()_1]] - `calls` [EXTRACTED]
- [[spline_numbers()]] - `calls` [EXTRACTED]
- [[string_63]] - `references` [EXTRACTED]
- [[way()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_243