---
source_file: "apps/service/face.cpp"
type: "code"
community: "Community 290"
location: "L84"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_290
---

# curve_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face.cpp]] · [apps/service/face.cpp:84](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/face.cpp:84)

```cpp
const brep::Curve* curve_of(const brep::Model& m, const brep::Edge& e) {
  return e.curve < m.curves.size() ? &m.curves[e.curve] : nullptr;
}
```
<!-- context:end -->

## Connections
- [[Curve_16]] - `references` [EXTRACTED]
- [[Edge_14]] - `references` [EXTRACTED]
- [[Model_19]] - `references` [EXTRACTED]
- [[cone_ends()]] - `calls` [EXTRACTED]
- [[edge_json()]] - `calls` [EXTRACTED]
- [[face.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_290