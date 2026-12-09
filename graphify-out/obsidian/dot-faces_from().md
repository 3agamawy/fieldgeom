---
source_file: "include/fieldgeom/brep/brick_tree.h"
type: "code"
community: "Community 39"
location: "L276"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_39
---

# .faces_from()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::Batch::faces_from` · in [[brick_tree.h]] · [include/fieldgeom/brep/brick_tree.h:276](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_tree.h:276)

```cpp
  FG_HD u32 faces_from(u32 child) const { return keep[seg0[child]]; }
```
<!-- context:end -->

## Connections
- [[dot-decide()]] - `calls` [EXTRACTED]
- [[dot-is_open()]] - `calls` [EXTRACTED]
- [[dot-write()_3]] - `calls` [EXTRACTED]
- [[Batch]] - `method` [EXTRACTED]
- [[FG_HD_4]] - `references` [EXTRACTED]
- [[FG_HD_5]] - `references` [EXTRACTED]
- [[grow()_2]] - `calls` [INFERRED]
- [[u32]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_39