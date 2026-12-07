---
source_file: "include/fieldgeom/brep/brick_tree.h"
type: "code"
community: "Community 95"
location: "L190"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_95
---

# .parent_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::Batch::parent_of` · in [[brick_tree.h]] · [include/fieldgeom/brep/brick_tree.h:190](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_tree.h:190)

```cpp
  FG_HD u32 parent_of(u32 child) const { return p0 + child / 8; }
```
<!-- context:end -->

## Connections
- [[dot-ref_of()]] - `calls` [EXTRACTED]
- [[Batch]] - `method` [EXTRACTED]
- [[FG_HD_2]] - `references` [EXTRACTED]
- [[grow()_3]] - `calls` [INFERRED]
- [[u32]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_95