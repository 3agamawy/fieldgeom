---
source_file: "include/fieldgeom/prim/formula_edges.h"
type: "code"
community: "Community 159"
location: "L47"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_159
---

# from_edge()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula_edges.h]] · [include/fieldgeom/prim/formula_edges.h:47](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula_edges.h:47)

```cpp
FG_HOT V from_edge(const Edge& e, const Point& p) {
  return {(p.hi.x - e.at[0]) + (p.lo.x - e.rest[0]), (p.hi.y - e.at[1]) + (p.lo.y - e.rest[1]),
          (p.hi.z - e.at[2]) + (p.lo.z - e.rest[2])};
}
```
<!-- context:end -->

## Connections
- [[Edge]] - `references` [EXTRACTED]
- [[FG_HOT_1]] - `references` [EXTRACTED]
- [[Point_3]] - `references` [EXTRACTED]
- [[close_look()]] - `calls` [INFERRED]
- [[formula_edges.h]] - `contains` [EXTRACTED]
- [[in_space()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_159