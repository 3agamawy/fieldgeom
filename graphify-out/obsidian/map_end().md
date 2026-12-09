---
source_file: "include/fieldgeom/prim/formula.h"
type: "code"
community: "Community 211"
location: "L765"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_211
---

# map_end()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primformula.h]] · [include/fieldgeom/prim/formula.h:765](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula.h:765)

```cpp
FG_HOT float map_end(std::uint32_t k) {
  return k < 6U ? static_cast<float>(k) : (k == 6U ? 7.0F : (k == 7U ? 12.0F : 25.0F));
}
```
<!-- context:end -->

## Connections
- [[FG_HOT_1]] - `references` [EXTRACTED]
- [[map_cell()]] - `calls` [EXTRACTED]
- [[primformula.h]] - `contains` [EXTRACTED]
- [[uint32_t_38]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_211