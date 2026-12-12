---
source_file: "src/brep/bezier.cpp"
type: "code"
community: "Community 6"
location: "L685"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_6
---

# inside_its_points()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bezier.cpp]] · [src/brep/bezier.cpp:685](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bezier.cpp:685)

```cpp
bool inside_its_points(const BSplineCurve& c) { return refuse(c, true) == nullptr; }
```
<!-- context:end -->

## Connections
- [[BSplineCurve]] - `references` [EXTRACTED]
- [[bezier.cpp]] - `contains` [EXTRACTED]
- [[edge_box()]] - `calls` [INFERRED]
- [[refuse()_2]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_6