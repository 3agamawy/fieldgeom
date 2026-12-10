---
source_file: "include/fieldgeom/brep/brick_tree.h"
type: "code"
community: "Community 67"
location: "L277"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_67
---

# .uses_from()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::Batch::uses_from` · in [[brick_tree.h]] · [include/fieldgeom/brep/brick_tree.h:277](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_tree.h:277)

```cpp
  FG_HD u32 uses_from(u32 child) const { return stay[item0[child]]; }
```
<!-- context:end -->

## Connections
- [[dot-decide()]] - `calls` [EXTRACTED]
- [[dot-is_open()]] - `calls` [EXTRACTED]
- [[dot-write()_3]] - `calls` [EXTRACTED]
- [[Batch]] - `method` [EXTRACTED]
- [[FG_HD_6]] - `references` [EXTRACTED]
- [[FG_HD_7]] - `references` [EXTRACTED]
- [[grow()_1]] - `calls` [INFERRED]
- [[u32]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_67