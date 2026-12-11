---
source_file: "include/fieldgeom/prim/formula.h"
type: "code"
community: "Community 163"
location: "L825"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_163
---

# outside()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primformula.h]] · [include/fieldgeom/prim/formula.h:825](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula.h:825)

```cpp
FG_HOT bool outside(const Slot& s) { return (s.facts & kLower) != 0U && s.lo > 0.0F; }
```
<!-- context:end -->

## Connections
- [[FG_HOT_1]] - `references` [EXTRACTED]
- [[Slot]] - `references` [EXTRACTED]
- [[close_look()]] - `calls` [EXTRACTED]
- [[finish()]] - `calls` [EXTRACTED]
- [[primformula.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_163