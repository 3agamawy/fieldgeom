---
source_file: "tests/spline_test.cpp"
type: "code"
community: "Community 291"
location: "L484"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_291
---

# Found

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[spline_test.cpp]] · [tests/spline_test.cpp:484](vscode://file/C:/Users/3agamawy/fieldgeom/tests/spline_test.cpp:484)

```cpp
struct Found {
  const fg::brep::Model* model = nullptr;
  const fg::brep::Curve* curve = nullptr;
  const fg::brep::Edge* edge = nullptr;
};
```
<!-- context:end -->

## Connections
- [[Curve_16]] - `references` [EXTRACTED]
- [[Edge_17]] - `references` [EXTRACTED]
- [[Model_21]] - `references` [EXTRACTED]
- [[curve_17]] - `defines` [EXTRACTED]
- [[edge_18]] - `defines` [EXTRACTED]
- [[find_curve()]] - `references` [EXTRACTED]
- [[model_22]] - `defines` [EXTRACTED]
- [[spline_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_291