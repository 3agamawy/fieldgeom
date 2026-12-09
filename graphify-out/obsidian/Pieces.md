---
source_file: "src/brep/patch_pieces.h"
type: "code"
community: "Community 260"
location: "L22"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_260
---

# Pieces

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::Pieces` · in [[patch_pieces.h]] · [src/brep/patch_pieces.h:22](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_pieces.h:22)

```cpp
struct Pieces {
  std::vector<brick::Piece> all;
  std::vector<brick::PieceNode> tree;
  std::vector<brick::TrimSide> sides;
  std::vector<brick::TrimNode> nodes;
  // Of the last face.
  std::vector<PartOfFace> parts;
  std::vector<Box3> rest;  // what no piece stands for
};
```
<!-- context:end -->

## Connections
- [[dot-PatchExport()]] - `references` [EXTRACTED]
- [[Box3]] - `references` [EXTRACTED]
- [[Filler]] - `references` [EXTRACTED]
- [[PartOfFace]] - `references` [EXTRACTED]
- [[PatchExport]] - `references` [EXTRACTED]
- [[Piece_7]] - `references` [EXTRACTED]
- [[PieceNode]] - `references` [EXTRACTED]
- [[TrimNode]] - `references` [EXTRACTED]
- [[TrimSide]] - `references` [EXTRACTED]
- [[all_1]] - `defines` [EXTRACTED]
- [[cut_into_pieces()]] - `references` [EXTRACTED]
- [[nodes_5]] - `defines` [EXTRACTED]
- [[parts_4]] - `defines` [EXTRACTED]
- [[patch_pieces.h]] - `contains` [EXTRACTED]
- [[rest_3]] - `defines` [EXTRACTED]
- [[sides_2]] - `defines` [EXTRACTED]
- [[tree_2]] - `defines` [EXTRACTED]
- [[vector_70]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_260