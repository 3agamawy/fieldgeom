---
source_file: "include/fieldgeom/brep/brick_tree.h"
type: "code"
community: "Community 95"
location: "L199"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_95
---

# .pad()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::Batch::pad` · in [[brick_tree.h]] · [include/fieldgeom/brep/brick_tree.h:199](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_tree.h:199)

```cpp
  // What float32 may be off when a feature is compared with others.
  FG_HD float pad(float err) const {
    return 8.0F * err + static_cast<float>(10.0 * (plan.eps + kSame) + kStray);
  }
```
<!-- context:end -->

## Connections
- [[dot-is_open()]] - `calls` [EXTRACTED]
- [[dot-use_stays()]] - `calls` [EXTRACTED]
- [[dot-vote_stays()]] - `calls` [EXTRACTED]
- [[Batch]] - `method` [EXTRACTED]
- [[FG_HD_7]] - `references` [EXTRACTED]
- [[FG_HD_8]] - `references` [EXTRACTED]
- [[grow()_3]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_95