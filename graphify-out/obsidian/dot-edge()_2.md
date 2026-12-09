---
source_file: "src/brep/fingerprint.cpp"
type: "code"
community: "Community 41"
location: "L129"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_41
---

# .edge()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepfingerprint.cpp]] · [src/brep/fingerprint.cpp:129](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint.cpp:129)

```cpp
  // As the loop runs it.
  void edge(const Edge& e, bool reversed) {
    const Curve none;
    const Curve& c = e.curve < m_.curves.size() ? m_.curves[e.curve] : none;
    const bool up = e.same_sense != reversed;
    put(static_cast<std::int64_t>(c.kind));
    if (e.v0 != e.v1 && e.v0 < m_.vertices.size() && e.v1 < m_.vertices.size()) {
      point(m_.vertices[reversed ? e.v1 : e.v0].point);
      point(m_.vertices[reversed ? e.v0 : e.v1].point);
    }
    if (c.kind == CurveKind::Line) return;
    if (is_conic(c.kind)) {
      point(c.frame.origin);
      direction((up ? 1.0 : -1.0) * c.frame.z);
      length(c.params[0]);
      if (c.kind == CurveKind::Ellipse) {
        length(c.params[1]);
        two_way(c.frame.x, c.params[0] - c.params[1]);  // a circle has no long axis
      } else if (c.kind != CurveKind::Circle) {
        length(c.params[1]);
        direction(c.frame.x);
      }
    } else if (has_data(m_, c)) {
      const BSplineCurve& b = m_.splines[c.spline];
      const std::size_t n = b.points.size();
      put(b.degree);
      for (std::size_t i = 0; i < n; ++i) point(b.points[up ? i : n - 1 - i]);
      if (!b.weights.empty()) {
        const double most = *std::max_element(b.weights.begin(), b.weights.end());
        for (std::size_t i = 0; i < n; ++i) {
          length(reach_ * b.weights[up ? i : n - 1 - i] / most);
        }
      }
      const std::size_t k = b.knots.size();
      const double lo = b.knots.front();
      const double hi = b.knots.back();
      for (std::size_t i = 0; i < k; ++i) {
        length(reach_ * (up ? b.knots[i] - lo : hi - b.knots[k - 1 - i]) / (hi - lo));
      }
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-direction()]] - `calls` [EXTRACTED]
- [[dot-face()_4]] - `calls` [EXTRACTED]
- [[dot-length()]] - `calls` [EXTRACTED]
- [[dot-point()_1]] - `calls` [EXTRACTED]
- [[dot-put()_2]] - `calls` [EXTRACTED]
- [[dot-two_way()]] - `calls` [EXTRACTED]
- [[Counter]] - `method` [EXTRACTED]
- [[Edge_18]] - `references` [EXTRACTED]
- [[has_data()]] - `calls` [EXTRACTED]
- [[is_conic()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_41