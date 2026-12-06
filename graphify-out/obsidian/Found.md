---
source_file: "tests/spline_test.cpp"
type: "code"
community: "Community 136"
location: "L474"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_136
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
- [[curve_2]] - `defines` [EXTRACTED]
- [[edge_3]] - `defines` [EXTRACTED]
- [[find_curve()]] - `references` [EXTRACTED]
- [[model_4]] - `defines` [EXTRACTED]
- [[spline_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_136