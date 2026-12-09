---
source_file: "include/fieldgeom/prim/formula.h"
type: "code"
community: "Community 163"
location: "L453"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_163
---

# greatest()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primformula.h]] · [include/fieldgeom/prim/formula.h:453](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula.h:453)

```cpp
FG_HOT Slot greatest(const Slot& a, const Slot& b) {
  return negated(least(negated(a), negated(b)));
}
```
<!-- context:end -->

## Connections
- [[FG_HOT_1]] - `references` [EXTRACTED]
- [[Hint]] - `references` [EXTRACTED]
- [[Plain]] - `references` [EXTRACTED]
- [[Slot]] - `references` [EXTRACTED]
- [[least()_2]] - `calls` [EXTRACTED]
- [[max_of()]] - `calls` [EXTRACTED]
- [[min_of()]] - `calls` [EXTRACTED]
- [[negated()]] - `calls` [EXTRACTED]
- [[primformula.h]] - `contains` [EXTRACTED]
- [[run()_3]] - `calls` [EXTRACTED]
- [[wedge()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_163