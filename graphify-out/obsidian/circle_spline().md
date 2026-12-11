---
source_file: "tests/bezier_test.cpp"
type: "code"
community: "Community 219"
location: "L572"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_219
---

# circle_spline()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bezier_test.cpp]] · [tests/bezier_test.cpp:572](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bezier_test.cpp:572)

```cpp
// --------------------------------------------------------------------- special positions
// A circle as a rational B-spline of degree 2, the way CAD systems write it: nine points, the
// corner ones with weight 1 / sqrt(2).
BSplineCurve circle_spline(double radius) {
  BSplineCurve c;
  c.degree = 2;
  const double h = std::sqrt(0.5);
  const double x[9] = {1, 1, 0, -1, -1, -1, 0, 1, 1};
  const double y[9] = {0, 1, 1, 1, 0, -1, -1, -1, 0};
  for (int i = 0; i < 9; ++i) {
    c.points.push_back({radius * x[i], radius * y[i], 0.0});
    c.weights.push_back(i % 2 == 0 ? 1.0 : h);
  }
  c.knots = {0, 0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 4};
  return c;
}
```
<!-- context:end -->

## Connections
- [[BSplineCurve]] - `references` [EXTRACTED]
- [[TEST()_16]] - `calls` [EXTRACTED]
- [[bezier_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_219