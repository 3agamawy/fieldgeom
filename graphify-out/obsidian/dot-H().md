---
source_file: "include/fieldgeom/brep/brick_tree.h"
type: "code"
community: "Community 95"
location: "L193"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_95
---

# .H()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::Batch::H` · in [[brick_tree.h]] · [include/fieldgeom/brep/brick_tree.h:193](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_tree.h:193)

```cpp
  FG_HD float H(u32 child) const { return static_cast<float>(corner_of(plan, place[child].level)); }
```
<!-- context:end -->

## Connections
- [[dot-feet()]] - `calls` [EXTRACTED]
- [[dot-is_open()]] - `calls` [EXTRACTED]
- [[Batch]] - `method` [EXTRACTED]
- [[FG_HD_3]] - `references` [EXTRACTED]
- [[corner_of()]] - `calls` [EXTRACTED]
- [[grow()_3]] - `calls` [INFERRED]
- [[u32]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_95