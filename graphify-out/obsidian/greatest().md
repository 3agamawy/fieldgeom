---
source_file: "include/fieldgeom/prim/formula.h"
type: "code"
community: "Community 188"
location: "L413"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_188
---

# greatest()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primformula.h]] · [include/fieldgeom/prim/formula.h:413](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula.h:413)

```cpp
FG_HD Slot greatest(const Slot& a, const Slot& b) { return negated(least(negated(a), negated(b))); }
```
<!-- context:end -->

## Connections
- [[FG_HD_2]] - `references` [EXTRACTED]
- [[Hint]] - `references` [EXTRACTED]
- [[Slot]] - `references` [EXTRACTED]
- [[least()_2]] - `calls` [EXTRACTED]
- [[max_of()]] - `calls` [EXTRACTED]
- [[min_of()]] - `calls` [EXTRACTED]
- [[negated()]] - `calls` [EXTRACTED]
- [[primformula.h]] - `contains` [EXTRACTED]
- [[run()_1]] - `calls` [EXTRACTED]
- [[wedge()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_188