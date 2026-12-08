---
source_file: "include/fieldgeom/prim/formula.h"
type: "code"
community: "Community 163"
location: "L439"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_163
---

# negated()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primformula.h]] · [include/fieldgeom/prim/formula.h:439](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula.h:439)

```cpp
FG_HOT Slot negated(const Slot& a) {
  return {-a.hi, -a.lo, ((a.facts & kLower) << 1) | ((a.facts & kUpper) >> 1), a.step};
}
```
<!-- context:end -->

## Connections
- [[FG_HOT_1]] - `references` [EXTRACTED]
- [[Slot]] - `references` [EXTRACTED]
- [[greatest()]] - `calls` [EXTRACTED]
- [[primformula.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_163