---
source_file: "include/fieldgeom/prim/formula_edges.h"
type: "code"
community: "Community 159"
location: "L43"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_159
---

# scaled_sum()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula_edges.h]] · [include/fieldgeom/prim/formula_edges.h:43](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula_edges.h:43)

```cpp
FG_HOT V scaled_sum(float a, V u, float b, V v) {
  return {a * u.x + b * v.x, a * u.y + b * v.y, a * u.z + b * v.z};
}
```
<!-- context:end -->

## Connections
- [[FG_HOT_1]] - `references` [EXTRACTED]
- [[V]] - `references` [EXTRACTED]
- [[close_look()]] - `calls` [INFERRED]
- [[formula_edges.h]] - `contains` [EXTRACTED]
- [[from_afar()]] - `calls` [EXTRACTED]
- [[to_edge()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_159