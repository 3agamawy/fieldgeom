---
source_file: "tests/spline_test.cpp"
type: "code"
community: "Fixture Solid Builders"
location: "L61"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# cubic()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[spline_test.cpp]] · [tests/spline_test.cpp:61](vscode://file/C:/Users/3agamawy/fieldgeom/tests/spline_test.cpp:61)

```cpp
BSplineCurve cubic(bool rational) {
  BSplineCurve c;
  c.degree = 3;
  c.points = {{0, 0, 0}, {5, 12, 1}, {14, -6, 3}, {22, 9, -2}, {31, 2, 4}, {40, -7, 0}, {48, 3, 2}};
  c.knots = {0.0, 0.0, 0.0, 0.0, 1.0, 2.5, 2.5, 4.0, 4.0, 4.0, 4.0};
  if (rational) c.weights = {1.0, 0.5, 2.0, 1.25, 0.75, 3.0, 1.0};
  return c;
}
```
<!-- context:end -->

## Connections
- [[BSplineCurve]] - `references` [EXTRACTED]
- [[TEST()_9]] - `calls` [EXTRACTED]
- [[spline_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders