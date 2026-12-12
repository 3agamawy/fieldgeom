---
source_file: "include/fieldgeom/prim/formula.h"
type: "code"
community: "Community 214"
location: "L196"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_214
---

# off_at()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primformula.h]] · [include/fieldgeom/prim/formula.h:196](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula.h:196)

```cpp
FG_HOT float off_at(const Step& l, V q) {
  return l.off * (abs_of(q.x) + abs_of(q.y) + abs_of(q.z) + l.size);
}
```
<!-- context:end -->

## Connections
- [[FG_HOT_1]] - `references` [EXTRACTED]
- [[Step]] - `references` [EXTRACTED]
- [[V]] - `references` [EXTRACTED]
- [[abs_of()]] - `calls` [EXTRACTED]
- [[close_look()]] - `calls` [EXTRACTED]
- [[in_space()]] - `calls` [EXTRACTED]
- [[near_of()_1]] - `calls` [EXTRACTED]
- [[primformula.h]] - `contains` [EXTRACTED]
- [[read()_2]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_214