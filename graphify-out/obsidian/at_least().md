---
source_file: "include/fieldgeom/prim/formula.h"
type: "code"
community: "Community 163"
location: "L442"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_163
---

# at_least()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primformula.h]] · [include/fieldgeom/prim/formula.h:442](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula.h:442)

```cpp
FG_HOT float at_least(const Slot& a) { return (a.facts & kLower) != 0U ? a.lo : -kFar; }
```
<!-- context:end -->

## Connections
- [[FG_HOT_1]] - `references` [EXTRACTED]
- [[Slot]] - `references` [EXTRACTED]
- [[finish()]] - `calls` [EXTRACTED]
- [[primformula.h]] - `contains` [EXTRACTED]
- [[rim_look()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_163