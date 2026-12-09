---
source_file: "include/fieldgeom/brep/patch.h"
type: "code"
community: "Community 188"
location: "L139"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_188
---

# Leaf

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchFace::Leaf` · in [[patch.h]] · [include/fieldgeom/brep/patch.h:139](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/patch.h:139)

```cpp
  struct Leaf {
    std::uint32_t first = 0;  // its control points, in points_
    double u0 = 0.0, u1 = 0.0, v0 = 0.0, v1 = 0.0;
    bool cut = true;  // the face's boundary passes through it
    Box3 box;
  };
```
<!-- context:end -->

## Connections
- [[Box3]] - `references` [EXTRACTED]
- [[PatchFace]] - `contains` [EXTRACTED]
- [[box_9]] - `defines` [EXTRACTED]
- [[cut_3]] - `defines` [EXTRACTED]
- [[first_5]] - `defines` [EXTRACTED]
- [[u0_2]] - `defines` [EXTRACTED]
- [[u1_1]] - `defines` [EXTRACTED]
- [[uint32_t_36]] - `references` [EXTRACTED]
- [[v0_4]] - `defines` [EXTRACTED]
- [[v1_4]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_188