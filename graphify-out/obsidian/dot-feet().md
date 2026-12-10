---
source_file: "include/fieldgeom/brep/brick_tree.h"
type: "code"
community: "Community 67"
location: "L260"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_67
---

# .feet()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::Batch::feet` · in [[brick_tree.h]] · [include/fieldgeom/brep/brick_tree.h:260](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_tree.h:260)

```cpp
  FG_HD void feet(u32 s, const FaceT<float>& f, Corners<float>& o) const {
    Corners<float> at;
    corners(seg_of[s], at);
    feet_of(f, at, seg[s].q, H(seg_of[s]), seg[s].wide, o);
    o.measure(rim[s]);
  }
```
<!-- context:end -->

## Connections
- [[dot-H()]] - `calls` [EXTRACTED]
- [[dot-corners()_4]] - `calls` [EXTRACTED]
- [[Batch]] - `method` [EXTRACTED]
- [[Corners_4]] - `references` [EXTRACTED]
- [[FG_HD_6]] - `references` [EXTRACTED]
- [[FG_HD_7]] - `references` [EXTRACTED]
- [[FaceT]] - `references` [EXTRACTED]
- [[feet_of()]] - `calls` [INFERRED]
- [[grow()_1]] - `calls` [INFERRED]
- [[u32]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_67