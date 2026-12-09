---
source_file: "include/fieldgeom/prim/formula_edges.h"
type: "code"
community: "Community 159"
location: "L142"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_159
---

# edge_off()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula_edges.h]] · [include/fieldgeom/prim/formula_edges.h:142](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula_edges.h:142)

```cpp
// How far off that can be.
FG_HOT float edge_off(const Edge& e, V d) {
  return 1.0e-6F * (abs_of(d.x) + abs_of(d.y) + abs_of(d.z) + e.radius);
}
```
<!-- context:end -->

## Connections
- [[Edge]] - `references` [EXTRACTED]
- [[FG_HOT_1]] - `references` [EXTRACTED]
- [[V]] - `references` [EXTRACTED]
- [[abs_of()]] - `calls` [INFERRED]
- [[close_look()]] - `calls` [INFERRED]
- [[formula_edges.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_159