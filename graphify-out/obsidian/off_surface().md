---
source_file: "include/fieldgeom/prim/formula.h"
type: "code"
community: "Community 163"
location: "L830"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_163
---

# off_surface()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primformula.h]] · [include/fieldgeom/prim/formula.h:830](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula.h:830)

```cpp
// Is the place certainly not on the part's surface? `e`: how exact the place is.
FG_HOT bool off_surface(const Slot& s, float e) { return s.lo > e || s.hi < -e; }
```
<!-- context:end -->

## Connections
- [[FG_HOT_1]] - `references` [EXTRACTED]
- [[Slot]] - `references` [EXTRACTED]
- [[close_look()]] - `calls` [EXTRACTED]
- [[primformula.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_163