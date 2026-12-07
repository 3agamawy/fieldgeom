---
source_file: "include/fieldgeom/brep/brick_tree.h"
type: "code"
community: "Community 95"
location: "L232"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_95
---

# .faces_from()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::Batch::faces_from` · in [[brick_tree.h]] · [include/fieldgeom/brep/brick_tree.h:232](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_tree.h:232)

```cpp
  FG_HD u32 faces_from(u32 child) const { return keep[seg0[child]]; }
```
<!-- context:end -->

## Connections
- [[dot-decide()]] - `calls` [EXTRACTED]
- [[dot-is_open()]] - `calls` [EXTRACTED]
- [[dot-write()_1]] - `calls` [EXTRACTED]
- [[Batch]] - `method` [EXTRACTED]
- [[FG_HD_3]] - `references` [EXTRACTED]
- [[grow()_3]] - `calls` [INFERRED]
- [[u32]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_95