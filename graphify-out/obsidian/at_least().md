---
source_file: "include/fieldgeom/prim/formula.h"
type: "code"
community: "Community 188"
location: "L402"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_188
---

# at_least()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primformula.h]] · [include/fieldgeom/prim/formula.h:402](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula.h:402)

```cpp
FG_HD float at_least(const Slot& a) { return (a.facts & kLower) != 0U ? a.lo : -kFar; }
```
<!-- context:end -->

## Connections
- [[FG_HD_2]] - `references` [EXTRACTED]
- [[Slot]] - `references` [EXTRACTED]
- [[finish()]] - `calls` [EXTRACTED]
- [[primformula.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_188