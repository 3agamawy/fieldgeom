---
source_file: "src/brep/fingerprint_text.cpp"
type: "code"
community: "Community 243"
location: "L58"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_243
---

# edge_text()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[fingerprint_text.cpp]] · [src/brep/fingerprint_text.cpp:58](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint_text.cpp:58)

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
    case CurveKind::Ellipse:
      return "ellipse" + axes + " a=" + mm(c.params[0]) + " b=" + mm(c.params[1]) + ends;
    case CurveKind::Hyperbola:
      return "hyperbola" + axes + " a=" + mm(c.params[0]) + " b=" + mm(c.params[1]) + ends;
    case CurveKind::Parabola:
      return "parabola" + axes + " f=" + mm(c.params[0]) + ends;
    default:
      break;
  }
  const BSplineCurve& b = m.splines[c.spline];
  std::string t = "spline degree=" + std::to_string(b.degree) + " t=" + plain({e.t0, e.t1}) +
                  " knots=" + plain(b.knots) +
                  (b.weights.empty() ? "" : " weights=" + plain(b.weights)) + " points=(";
  for (std::size_t i = 0; i < b.points.size(); ++i) {
    const Vec3& p = b.points[i];
    t += (i == 0 ? "" : ", ") + mm(p.x) + ", " + mm(p.y) + ", " + mm(p.z);
  }
  return t + ")" + ends;
}
```
<!-- context:end -->

## Connections
- [[Edge_13]] - `references` [EXTRACTED]
- [[Model_10]] - `references` [EXTRACTED]
- [[equation_text()]] - `calls` [EXTRACTED]
- [[fingerprint_text.cpp]] - `contains` [EXTRACTED]
- [[has_data()]] - `calls` [INFERRED]
- [[mm()]] - `calls` [EXTRACTED]
- [[place()_1]] - `calls` [EXTRACTED]
- [[plain()_1]] - `calls` [EXTRACTED]
- [[string_44]] - `references` [EXTRACTED]
- [[way()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_243