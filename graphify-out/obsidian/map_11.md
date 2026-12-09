---
source_file: "include/fieldgeom/prim/formula.h"
type: "code"
community: "Community 255"
location: "L97"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_255
---

# map

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primformula.h]] · [include/fieldgeom/prim/formula.h:97](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula.h:97)

```cpp
  std::uint32_t grown = 0;             // it has a kOffset
  float cell[3] = {0.0F, 0.0F, 0.0F};  // of the map, see cell_of(). 0: there can be no map
  const Active* map = nullptr;         // what matters in each cell. Null: every step is done
```
<!-- context:end -->

## Connections
- [[View_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_255