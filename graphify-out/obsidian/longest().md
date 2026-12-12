---
source_file: "include/fieldgeom/prim/formula.h"
type: "code"
community: "Community 147"
location: "L540"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_147
---

# longest()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primformula.h]] · [include/fieldgeom/prim/formula.h:540](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula.h:540)

```cpp
FG_HOT V longest(V to, V from, bool box) {
  const V d{to.x - from.x, to.y - from.y, to.z - from.z};
  if (abs_of(d.z) >= (box ? max_of(abs_of(d.x), abs_of(d.y)) : length(d.x, d.y))) {
    return {0.0F, 0.0F, d.z};
  }
  if (!box) {
    return {d.x, d.y, 0.0F};
  }
  return abs_of(d.x) >= abs_of(d.y) ? V{d.x, 0.0F, 0.0F} : V{0.0F, d.y, 0.0F};
}
```
<!-- context:end -->

## Connections
- [[FG_HOT_1]] - `references` [EXTRACTED]
- [[V]] - `references` [EXTRACTED]
- [[abs_of()]] - `calls` [EXTRACTED]
- [[length()_1]] - `calls` [EXTRACTED]
- [[max_of()]] - `calls` [EXTRACTED]
- [[primformula.h]] - `contains` [EXTRACTED]
- [[read()_2]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_147