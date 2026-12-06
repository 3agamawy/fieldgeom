---
source_file: "tests/spline_test.cpp"
type: "code"
community: "Fixture Solid Builders"
location: "L79"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# low()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[spline_test.cpp]] · [tests/spline_test.cpp:79](vscode://file/C:/Users/3agamawy/fieldgeom/tests/spline_test.cpp:79)

```cpp
double low(const BSplineCurve& c) { return c.knots[c.degree]; }
```
<!-- context:end -->

## Connections
- [[BSplineCurve]] - `references` [EXTRACTED]
- [[TEST()_9]] - `calls` [EXTRACTED]
- [[by_definition()]] - `calls` [EXTRACTED]
- [[spline_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders