---
source_file: "include/fieldgeom/brep/brick_tree.h"
type: "code"
community: "Community 67"
location: "L197"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_67
---

# .face_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::Batch::face_of` · in [[brick_tree.h]] · [include/fieldgeom/brep/brick_tree.h:197](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_tree.h:197)

```cpp
  FG_HD const FaceT<float>& face_of(u32 ref) const { return parts.faces[face[ref] & ~kInBit]; }
```
<!-- context:end -->

## Connections
- [[Batch]] - `method` [EXTRACTED]
- [[FG_HD_6]] - `references` [EXTRACTED]
- [[FG_HD_7]] - `references` [EXTRACTED]
- [[grow()_1]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_67