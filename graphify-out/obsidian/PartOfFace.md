---
source_file: "src/brep/patch_pieces.h"
type: "code"
community: "Community 260"
location: "L16"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_260
---

# PartOfFace

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PartOfFace` · in [[patch_pieces.h]] · [src/brep/patch_pieces.h:16](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_pieces.h:16)

```cpp
// A part of a face: what stands below one place of the tree.
struct PartOfFace {
  std::uint32_t tree = 0;  // as PieceNode::child
  double error = 0.0;      // the face is within this of its pieces, float32 included
  Box3 box;
};
```
<!-- context:end -->

## Connections
- [[Box3]] - `references` [EXTRACTED]
- [[Pieces]] - `references` [EXTRACTED]
- [[box_14]] - `defines` [EXTRACTED]
- [[error_3]] - `defines` [EXTRACTED]
- [[patch_pieces.h]] - `contains` [EXTRACTED]
- [[tree_1]] - `defines` [EXTRACTED]
- [[uint32_t_52]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_260