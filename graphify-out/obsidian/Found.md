---
source_file: "tests/spline_test.cpp"
type: "code"
community: "B-rep Model Geometry"
location: "L474"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/B-rep_Model_Geometry
---

# Found

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[spline_test.cpp]] · [tests/spline_test.cpp:474](vscode://file/C:/Users/3agamawy/fieldgeom/tests/spline_test.cpp:474)

```cpp
struct Found {
  const fg::brep::Model* model = nullptr;
  const fg::brep::Curve* curve = nullptr;
  const fg::brep::Edge* edge = nullptr;
};
```
<!-- context:end -->

## Connections
- [[Curve]] - `references` [EXTRACTED]
- [[Edge]] - `references` [EXTRACTED]
- [[Model]] - `references` [EXTRACTED]
- [[curve_3]] - `defines` [EXTRACTED]
- [[edge_2]] - `defines` [EXTRACTED]
- [[find_curve()]] - `references` [EXTRACTED]
- [[model_1]] - `defines` [EXTRACTED]
- [[spline_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/B-rep_Model_Geometry