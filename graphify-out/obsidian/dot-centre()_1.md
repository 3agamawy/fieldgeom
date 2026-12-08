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

# .centre()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::Batch::centre` · in [[brick_tree.h]] · [include/fieldgeom/brep/brick_tree.h:193](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_tree.h:193)

```cpp
  FG_HD P<float> centre(u32 child) const { return low(centre_of(plan, place[child])); }
```
<!-- context:end -->

## Connections
- [[dot-corners()_1]] - `calls` [EXTRACTED]
- [[dot-is_open()]] - `calls` [EXTRACTED]
- [[Batch]] - `method` [EXTRACTED]
- [[FG_HD_5]] - `references` [EXTRACTED]
- [[centre_of()]] - `calls` [EXTRACTED]
- [[grow()_3]] - `calls` [INFERRED]
- [[low()_2]] - `calls` [EXTRACTED]
- [[u32]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_95