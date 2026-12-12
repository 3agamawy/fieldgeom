---
source_file: "src/brep/fingerprint_text.cpp"
type: "code"
community: "Community 243"
location: "L267"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_243
---

# read_spline()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[fingerprint_text.cpp]] · [src/brep/fingerprint_text.cpp:267](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint_text.cpp:267)

```cpp
// The parameters `t` come only with an edge.
void read_spline(Line& line, Model& m, Curve& c, Edge* e) {
  BSplineCurve b;
  const double degree = line.number("degree=");
  const std::vector<double> t = e != nullptr ? line.list("t=") : std::vector<double>{0.0, 1.0};
  b.knots = line.list("knots=");
  if (line.take("weights=")) b.weights = line.list("");
  const std::vector<double> p = line.list("points=");
  const std::size_t n = p.size() / 3;
  if (!line.good() || !(degree >= 1.0 && degree <= kMaxCurveDegree) ||
      degree != std::floor(degree) || t.size() != 2 || t[0] == t[1] || p.size() % 3 != 0 ||
      static_cast<double>(n) <= degree ||
      b.knots.size() != n + static_cast<std::size_t>(degree) + 1 || !weights_ok(b.weights, n) ||
      !knots_ok(b.knots)) {
    return line.fail();
  }
  b.degree = static_cast<std::uint32_t>(degree);
  for (std::size_t i = 0; i < n; ++i) b.points.push_back({p[3 * i], p[3 * i + 1], p[3 * i + 2]});
  c.kind = CurveKind::BSpline;
  c.spline = static_cast<std::uint32_t>(m.splines.size());
  m.splines.push_back(std::move(b));
  if (e != nullptr) {
    e->t0 = t[0];
    e->t1 = t[1];
    e->same_sense = t[1] > t[0];
  }
}
```
<!-- context:end -->

## Connections
- [[Curve_15]] - `references` [EXTRACTED]
- [[Edge_11]] - `references` [EXTRACTED]
- [[Line]] - `references` [EXTRACTED]
- [[Model_22]] - `references` [EXTRACTED]
- [[fingerprint_text.cpp]] - `contains` [EXTRACTED]
- [[knots_ok()]] - `calls` [EXTRACTED]
- [[read_edge()]] - `calls` [EXTRACTED]
- [[read_swept()]] - `calls` [EXTRACTED]
- [[weights_ok()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_243