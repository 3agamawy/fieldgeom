---
source_file: "src/brep/fingerprint_text.cpp"
type: "code"
community: "Community 243"
location: "L88"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_243
---

# swept_text()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[fingerprint_text.cpp]] · [src/brep/fingerprint_text.cpp:88](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint_text.cpp:88)

```cpp
// The curve a surface of revolution or extrusion sweeps.
std::string swept_text(const Model& m, const Curve& c) {
  const std::string o = " o=" + place(c.frame.origin);
  const std::string axes = o + " x=" + way(c.frame.x) + " z=" + way(c.frame.z);
  switch (c.kind) {
    case CurveKind::Line:
      return "line" + o + " x=" + way(c.frame.x / norm(c.frame.x));
    case CurveKind::Circle:
      return "circle" + axes + " r=" + mm(c.params[0]);
    case CurveKind::Ellipse:
      return "ellipse" + axes + " a=" + mm(c.params[0]) + " b=" + mm(c.params[1]);
    default:
      break;
  }
  if (c.kind != CurveKind::BSpline || !has_data(m, c)) return "?";
  const BSplineCurve& b = m.splines[c.spline];
  return "spline degree=" + std::to_string(b.degree) + spline_numbers(b.knots, b.weights, b.points);
}
```
<!-- context:end -->

## Connections
- [[Curve_15]] - `references` [EXTRACTED]
- [[Model_18]] - `references` [EXTRACTED]
- [[fingerprint_text.cpp]] - `contains` [EXTRACTED]
- [[has_data()]] - `calls` [INFERRED]
- [[mm()_1]] - `calls` [EXTRACTED]
- [[place()_1]] - `calls` [EXTRACTED]
- [[spline_numbers()]] - `calls` [EXTRACTED]
- [[string_66]] - `references` [EXTRACTED]
- [[surface_text()]] - `calls` [EXTRACTED]
- [[way()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_243