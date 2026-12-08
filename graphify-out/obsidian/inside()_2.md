---
source_file: "include/fieldgeom/prim/formula.h"
type: "code"
community: "Community 188"
location: "L621"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_188
---

# inside()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primformula.h]] · [include/fieldgeom/prim/formula.h:621](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula.h:621)

```cpp
FG_HD bool inside(const Slot& s) { return (s.facts & kUpper) != 0U && s.hi < 0.0F; }
```
<!-- context:end -->

## Connections
- [[FG_HD_2]] - `references` [EXTRACTED]
- [[Slot]] - `references` [EXTRACTED]
- [[finish()]] - `calls` [EXTRACTED]
- [[primformula.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_188