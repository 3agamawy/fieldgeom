---
source_file: "include/fieldgeom/prim/formula.h"
type: "code"
community: "Community 163"
location: "L456"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_163
---

# grown()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primformula.h]] · [include/fieldgeom/prim/formula.h:456](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula.h:456)

```cpp
FG_HOT Slot grown(Slot a, float r, float off) {
  a.lo = a.lo - r;
  a.hi = a.hi - r;
  const float e = off + 1.8e-7F * (abs_of(a.lo) + abs_of(a.hi));
  a.lo -= e;
  a.hi += e;
  if (r > 0.0F) {
    a.facts &= kUpper | (a.lo > 0.0F ? kLower : 0U);
  } else {
    a.facts &= kLower | (a.hi < 0.0F ? kUpper : 0U);
  }
  return a;
}
```
<!-- context:end -->

## Connections
- [[FG_HOT_1]] - `references` [EXTRACTED]
- [[Hint]] - `references` [EXTRACTED]
- [[Plain]] - `references` [EXTRACTED]
- [[Slot]] - `references` [EXTRACTED]
- [[abs_of()]] - `calls` [EXTRACTED]
- [[primformula.h]] - `contains` [EXTRACTED]
- [[run()_3]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_163