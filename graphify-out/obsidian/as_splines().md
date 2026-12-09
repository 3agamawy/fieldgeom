---
source_file: "tests/curve_edges_test.cpp"
type: "code"
community: "Community 34"
location: "L57"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_34
---

# as_splines()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[curve_edges_test.cpp]] · [tests/curve_edges_test.cpp:57](vscode://file/C:/Users/3agamawy/fieldgeom/tests/curve_edges_test.cpp:57)

```cpp
// Writes every line as a B-spline curve of degree 1, and every arc of a circle or an ellipse as
// a rational one of degree 2, which states the same curve. The edges then run over the new
// curves' parameters.
void as_splines(fg::brep::Model& m) {
  using namespace fg::brep;
  for (Edge& e : m.edges) {
    const Curve old = m.curves[e.curve];
    if (!is_exact(old.kind)) {
      continue;
    }
    BSplineCurve s;
    double length = 1.0;
    if (old.kind == CurveKind::Line) {
      s.degree = 1;
      s.points = {m.vertices[e.same_sense ? e.v0 : e.v1].point,
                  m.vertices[e.same_sense ? e.v1 : e.v0].point};
      s.knots = {0.0, 0.0, 1.0, 1.0};
    } else {
      const double a = old.params[0];
      const double b = old.kind == CurveKind::Circle ? old.params[0] : old.params[1];
      const double lo = std::min(e.t0, e.t1);
      const double hi = e.v0 == e.v1 ? lo + 2 * kPi : std::max(e.t0, e.t1);
      // Arcs of a quarter turn at most.
      const int n = std::max(1, static_cast<int>(std::ceil((hi - lo) / (0.5 * kPi) - 1e-9)));
      const double step = (hi - lo) / n;
      const double w = std::cos(0.5 * step);
      const auto at = [&](double t, double scale) {
        return old.frame.origin + (scale * a * std::cos(t)) * old.frame.x +
               (scale * b * std::sin(t)) * old.frame.y;
      };
      s.degree = 2;
      s.knots = {0.0};
      for (int k = 0; k < n; ++k) {
        s.points.push_back(at(lo + k * step, 1.0));
        s.weights.push_back(1.0);
        s.points.push_back(at(lo + (k + 0.5) * step, 1.0 / w));
        s.weights.push_back(w);
        s.knots.push_back(k);
        s.knots.push_back(k);
      }
      s.points.push_back(e.v0 == e.v1 ? s.points.front() : at(hi, 1.0));
      s.weights.push_back(1.0);
      s.knots.insert(s.knots.end(), 3, static_cast<double>(n));
      length = n;
    }
    e.t0 = e.same_sense ? 0.0 : length;
    e.t1 = e.same_sense ? length : 0.0;
    Curve c;
    c.kind = CurveKind::BSpline;
    c.spline = static_cast<std::uint32_t>(m.splines.size());
    c.source = old.source;
    m.splines.push_back(std::move(s));
    e.curve = static_cast<std::uint32_t>(m.curves.size());
    m.curves.push_back(c);
  }
}
```
<!-- context:end -->

## Connections
- [[Model_25]] - `references` [EXTRACTED]
- [[TEST()_20]] - `calls` [EXTRACTED]
- [[curve_edges_test.cpp]] - `contains` [EXTRACTED]
- [[make_case()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_34