---
source_file: "tests/spline_test.cpp"
type: "code"
community: "Community 272"
location: "L79"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_272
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
- [[TEST()_31]] - `calls` [EXTRACTED]
- [[by_definition()_1]] - `calls` [EXTRACTED]
- [[spline_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_272