---
source_file: "tests/spline_test.cpp"
type: "code"
community: "Fixture Solid Builders"
location: "L52"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# quarter()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[spline_test.cpp]] · [tests/spline_test.cpp:52](vscode://file/C:/Users/3agamawy/fieldgeom/tests/spline_test.cpp:52)

```cpp
// A quarter of that circle, from the x direction to the y direction.
BSplineCurve quarter(Vec3 centre, Vec3 x, Vec3 y, double r) {
  BSplineCurve c;
  c.degree = 2;
  c.points = {centre + r * x, centre + r * x + r * y, centre + r * y};
  c.weights = {1.0, kRootHalf, 1.0};
  c.knots = {0.0, 0.0, 0.0, 1.0, 1.0, 1.0};
  return c;
}
```
<!-- context:end -->

## Connections
- [[BSplineCurve]] - `references` [EXTRACTED]
- [[TEST()_9]] - `calls` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[spline_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders