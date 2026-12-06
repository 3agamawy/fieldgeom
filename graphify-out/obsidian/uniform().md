---
source_file: "tests/spline_test.cpp"
type: "code"
community: "Fixture Solid Builders"
location: "L71"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# uniform()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[spline_test.cpp]] · [tests/spline_test.cpp:71](vscode://file/C:/Users/3agamawy/fieldgeom/tests/spline_test.cpp:71)

```cpp
// Knots at equal distances and none repeated: the curve does not reach its end control points.
BSplineCurve uniform() {
  BSplineCurve c;
  c.degree = 2;
  c.points = {{-5, -5, 0}, {5, 5, 0}, {35, 5, 0}, {45, -5, 0}};
  c.knots = {-2.0, -1.0, 0.0, 1.0, 2.0, 3.0, 4.0};
  return c;
}
```
<!-- context:end -->

## Connections
- [[BSplineCurve]] - `references` [EXTRACTED]
- [[TEST()_9]] - `calls` [EXTRACTED]
- [[spline_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders