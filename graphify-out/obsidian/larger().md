---
source_file: "include/fieldgeom/brep/brick_kernel.h"
type: "code"
community: "Community 301"
location: "L148"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_301
---

# larger()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_kernel.h]] · [include/fieldgeom/brep/brick_kernel.h:148](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_kernel.h:148)

```cpp
FG_HD float larger(float a, float b) { return a < b ? b : a; }
```
<!-- context:end -->

## Connections
- [[FG_HD_4]] - `references` [EXTRACTED]
- [[brick_kernel.h]] - `contains` [EXTRACTED]
- [[evaluate()_4]] - `calls` [EXTRACTED]
- [[grow()_3]] - `calls` [INFERRED]
- [[lookup()]] - `calls` [INFERRED]
- [[reach_of()]] - `calls` [INFERRED]
- [[score_solid()]] - `calls` [INFERRED]
- [[settle_side()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_301