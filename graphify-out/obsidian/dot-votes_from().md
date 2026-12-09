---
source_file: "include/fieldgeom/brep/brick_tree.h"
type: "code"
community: "Community 39"
location: "L278"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_39
---

# .votes_from()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::Batch::votes_from` · in [[brick_tree.h]] · [include/fieldgeom/brep/brick_tree.h:278](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_tree.h:278)

```cpp
  FG_HD u32 votes_from(u32 child) const { return left[part0[seg0[child]]]; }
```
<!-- context:end -->

## Connections
- [[Batch]] - `method` [EXTRACTED]
- [[FG_HD_4]] - `references` [EXTRACTED]
- [[FG_HD_5]] - `references` [EXTRACTED]
- [[grow()_2]] - `calls` [INFERRED]
- [[u32]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_39