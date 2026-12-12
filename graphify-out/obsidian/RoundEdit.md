---
source_file: "include/fieldgeom/feature/edit.h"
type: "code"
community: "Community 427"
location: "L48"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_427
---

# RoundEdit

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::feature::RoundEdit` · in [[edit.h]] · [include/fieldgeom/feature/edit.h:48](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/feature/edit.h:48)

```cpp
struct RoundEdit {
  EditOp op = EditOp::Remove;
  double radius = 0.0;  // Resize: the new radius of the hole or boss, mm
  Vec3 by;              // Move: in the solid's own frame, square to the feature's axis, mm
};
```
<!-- context:end -->

## Connections
- [[EditOp]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[by_4]] - `defines` [EXTRACTED]
- [[edit.h]] - `contains` [EXTRACTED]
- [[op_11]] - `defines` [EXTRACTED]
- [[radius_13]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_427