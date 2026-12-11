---
source_file: "include/fieldgeom/brep/brick_tree.h"
type: "code"
community: "Community 39"
location: "L195"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_39
---

# .centre()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::Batch::centre` · in [[brick_tree.h]] · [include/fieldgeom/brep/brick_tree.h:195](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_tree.h:195)

```cpp
  FG_HD P<float> centre(u32 child) const { return low(centre_of(plan, place[child])); }
```
<!-- context:end -->

## Connections
- [[dot-corners()_4]] - `calls` [EXTRACTED]
- [[dot-is_open()]] - `calls` [EXTRACTED]
- [[dot-on_patch()]] - `calls` [EXTRACTED]
- [[Batch]] - `method` [EXTRACTED]
- [[FG_HD_5]] - `references` [EXTRACTED]
- [[ask()_1]] - `calls` [INFERRED]
- [[centre_of()]] - `calls` [EXTRACTED]
- [[low()]] - `calls` [EXTRACTED]
- [[u32]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_39