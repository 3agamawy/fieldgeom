---
source_file: "include/fieldgeom/brep/brick_tree.h"
type: "code"
community: "Community 95"
location: "L196"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_95
---

# .face_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::Batch::face_of` · in [[brick_tree.h]] · [include/fieldgeom/brep/brick_tree.h:196](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_tree.h:196)

```cpp
  FG_HD const FaceT<float>& face_of(u32 ref) const { return parts.faces[face[ref] & ~kInBit]; }
```
<!-- context:end -->

## Connections
- [[Batch]] - `method` [EXTRACTED]
- [[FG_HD_5]] - `references` [EXTRACTED]
- [[grow()_3]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_95