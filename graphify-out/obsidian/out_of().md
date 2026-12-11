---
source_file: "include/fieldgeom/prim/formula.h"
type: "code"
community: "Community 214"
location: "L188"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_214
---

# out_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primformula.h]] · [include/fieldgeom/prim/formula.h:188](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula.h:188)

```cpp
FG_HOT V out_of(const Step& l, V d) {
  if (l.upright != 0U) {
    return d;
  }
  return {l.turn[0] * d.x + l.turn[4] * d.y + l.turn[8] * d.z,
          l.turn[1] * d.x + l.turn[5] * d.y + l.turn[9] * d.z,
          l.turn[2] * d.x + l.turn[6] * d.y + l.turn[10] * d.z};
}
```
<!-- context:end -->

## Connections
- [[FG_HOT_1]] - `references` [EXTRACTED]
- [[Step]] - `references` [EXTRACTED]
- [[V]] - `references` [EXTRACTED]
- [[close_look()]] - `calls` [EXTRACTED]
- [[near_of()_1]] - `calls` [EXTRACTED]
- [[primformula.h]] - `contains` [EXTRACTED]
- [[read()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_214