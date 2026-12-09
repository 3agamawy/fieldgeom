---
source_file: "include/fieldgeom/brep/brick_tree.h"
type: "code"
community: "Community 95"
location: "L202"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_95
---

# .corners()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::Batch::corners` · in [[brick_tree.h]] · [include/fieldgeom/brep/brick_tree.h:202](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_tree.h:202)

```cpp
  FG_HD void corners(u32 child, Corners<float>& o) const {
    o.start(centre(child), static_cast<float>(half_of(plan, place[child].level) * (1.0 + 1e-6)));
  }
```
<!-- context:end -->

## Connections
- [[dot-centre()_1]] - `calls` [EXTRACTED]
- [[dot-feet()]] - `calls` [EXTRACTED]
- [[Batch]] - `method` [EXTRACTED]
- [[Corners_4]] - `references` [EXTRACTED]
- [[FG_HD_7]] - `references` [EXTRACTED]
- [[FG_HD_8]] - `references` [EXTRACTED]
- [[grow()_3]] - `calls` [INFERRED]
- [[half_of()]] - `calls` [EXTRACTED]
- [[u32]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_95