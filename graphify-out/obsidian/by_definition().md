---
source_file: "tests/spline_test.cpp"
type: "code"
community: "Fixture Solid Builders"
location: "L93"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# by_definition()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[spline_test.cpp]] · [tests/spline_test.cpp:93](vscode://file/C:/Users/3agamawy/fieldgeom/tests/spline_test.cpp:93)

```cpp
Vec3 by_definition(const BSplineCurve& c, double t) {
  // The definition covers the half-open spans: the curve's last parameter is approached from
  // below.
  if (t >= high(c)) t = std::nextafter(high(c), low(c));
  Vec3 sum;
  double weight = 0.0;
  for (std::size_t i = 0; i < c.points.size(); ++i) {
    const double b = basis(c.knots, i, c.degree, t) * (c.weights.empty() ? 1.0 : c.weights[i]);
    sum = sum + b * c.points[i];
    weight += b;
  }
  return sum / weight;
}
```
<!-- context:end -->

## Connections
- [[BSplineCurve]] - `references` [EXTRACTED]
- [[TEST()_9]] - `calls` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[basis()]] - `calls` [EXTRACTED]
- [[high()]] - `calls` [EXTRACTED]
- [[low()]] - `calls` [EXTRACTED]
- [[spline_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders