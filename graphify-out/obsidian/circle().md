---
source_file: "tests/spline_test.cpp"
type: "code"
community: "Spline and Edge Tests"
location: "L37"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Spline_and_Edge_Tests
---

# circle()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[spline_test.cpp]] · [tests/spline_test.cpp:37](vscode://file/C:/Users/3agamawy/fieldgeom/tests/spline_test.cpp:37)

```cpp
// A whole circle as a rational curve of degree 2: nine control points on the square around it.
// It starts `start` quarter turns from the x direction and runs towards y.
BSplineCurve circle(Vec3 centre, Vec3 x, Vec3 y, double r, int start) {
  static const int kDir[8][2] = {{1, 0},  {1, 1},   {0, 1},  {-1, 1},
                                 {-1, 0}, {-1, -1}, {0, -1}, {1, -1}};
  BSplineCurve c;
  c.degree = 2;
  for (int i = 0; i <= 8; ++i) {
    const int* d = kDir[(i + 2 * start) % 8];
    c.points.push_back(centre + (r * d[0]) * x + (r * d[1]) * y);
    c.weights.push_back(i % 2 == 1 ? kRootHalf : 1.0);
  }
  c.knots = {0.0, 0.0, 0.0, 0.25, 0.25, 0.5, 0.5, 0.75, 0.75, 1.0, 1.0, 1.0};
  return c;
}
```
<!-- context:end -->

## Connections
- [[dot-Ring()]] - `calls` [EXTRACTED]
- [[BSplineCurve]] - `references` [EXTRACTED]
- [[TEST()_8]] - `calls` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[spline_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Spline_and_Edge_Tests