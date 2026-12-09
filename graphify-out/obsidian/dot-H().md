---
source_file: "include/fieldgeom/brep/brick_tree.h"
type: "code"
community: "Community 67"
location: "L195"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_67
---

# .H()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::Batch::H` · in [[brick_tree.h]] · [include/fieldgeom/brep/brick_tree.h:195](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_tree.h:195)

```cpp
  FG_HD float H(u32 child) const { return static_cast<float>(corner_of(plan, place[child].level)); }
```
<!-- context:end -->

## Connections
- [[dot-feet()]] - `calls` [EXTRACTED]
- [[dot-is_open()]] - `calls` [EXTRACTED]
- [[dot-on_patch()]] - `calls` [EXTRACTED]
- [[Batch]] - `method` [EXTRACTED]
- [[FG_HD_6]] - `references` [EXTRACTED]
- [[FG_HD_7]] - `references` [EXTRACTED]
- [[corner_of()]] - `calls` [EXTRACTED]
- [[grow()_2]] - `calls` [INFERRED]
- [[u32]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_67