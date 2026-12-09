---
source_file: "include/fieldgeom/brep/brick_tree.h"
type: "code"
community: "Community 39"
location: "L196"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_39
---

# .ref_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::Batch::ref_of` · in [[brick_tree.h]] · [include/fieldgeom/brep/brick_tree.h:196](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_tree.h:196)

```cpp
  FG_HD u32 ref_of(u32 s) const { return face0[parent_of(seg_of[s])] + (s - seg0[seg_of[s]]); }
```
<!-- context:end -->

## Connections
- [[dot-parent_of()]] - `calls` [EXTRACTED]
- [[Batch]] - `method` [EXTRACTED]
- [[FG_HD_4]] - `references` [EXTRACTED]
- [[FG_HD_5]] - `references` [EXTRACTED]
- [[grow()_2]] - `calls` [INFERRED]
- [[u32]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_39