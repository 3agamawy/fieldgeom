---
source_file: "include/fieldgeom/brep/brick_patch.h"
type: "code"
community: "Community 60"
location: "L55"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_60
---

# PieceNode

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::PieceNode` · in [[brick_patch.h]] · [include/fieldgeom/brep/brick_patch.h:55](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_patch.h:55)

```cpp
// The pieces of a face are the leaves of a tree of boxes. A cell lists a few places of that tree.
struct PieceNode {
  V3 lo[2], hi[2];         // the boxes of its two children, about Patches::x, y, z
  std::uint32_t child[2];  // with kIsPiece: a piece
};
```
<!-- context:end -->

## Connections
- [[Engine]] - `references` [EXTRACTED]
- [[Patches]] - `references` [EXTRACTED]
- [[Pieces]] - `references` [EXTRACTED]
- [[Tables]] - `references` [EXTRACTED]
- [[V3]] - `references` [EXTRACTED]
- [[brick_patch.h]] - `contains` [EXTRACTED]
- [[child_8]] - `defines` [EXTRACTED]
- [[hi_28]] - `defines` [EXTRACTED]
- [[lo_29]] - `defines` [EXTRACTED]
- [[uint32_t_102]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_60