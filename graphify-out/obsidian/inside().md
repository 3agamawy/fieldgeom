---
source_file: "include/fieldgeom/prim/formula.h"
type: "code"
community: "Community 163"
location: "L826"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_163
---

# inside()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primformula.h]] · [include/fieldgeom/prim/formula.h:826](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula.h:826)

```cpp
FG_HOT bool inside(const Slot& s) { return (s.facts & kUpper) != 0U && s.hi < 0.0F; }
```
<!-- context:end -->

## Connections
- [[FG_HOT_1]] - `references` [EXTRACTED]
- [[Slot]] - `references` [EXTRACTED]
- [[close_look()]] - `calls` [EXTRACTED]
- [[finish()]] - `calls` [EXTRACTED]
- [[primformula.h]] - `contains` [EXTRACTED]
- [[rim_look()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_163