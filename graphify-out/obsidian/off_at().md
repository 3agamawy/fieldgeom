---
source_file: "include/fieldgeom/prim/formula.h"
type: "code"
community: "Community 218"
location: "L174"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_218
---

# off_at()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primformula.h]] · [include/fieldgeom/prim/formula.h:174](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula.h:174)

```cpp
FG_HD float off_at(const Step& l, V q) {
  return l.off * (abs_of(q.x) + abs_of(q.y) + abs_of(q.z) + l.size);
}
```
<!-- context:end -->

## Connections
- [[FG_HD_2]] - `references` [EXTRACTED]
- [[Step]] - `references` [EXTRACTED]
- [[V]] - `references` [EXTRACTED]
- [[abs_of()]] - `calls` [EXTRACTED]
- [[near_of()_1]] - `calls` [EXTRACTED]
- [[primformula.h]] - `contains` [EXTRACTED]
- [[read()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_218