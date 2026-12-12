---
source_file: "include/fieldgeom/brep/brick_patch.h"
type: "code"
community: "Community 60"
location: "L61"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_60
---

# Patches

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::Patches` · in [[brick_patch.h]] · [include/fieldgeom/brep/brick_patch.h:61](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_patch.h:61)

```cpp
struct Patches {
  const Piece* pieces;
  const PieceNode* tree;
  const TrimSide* sides;
  const TrimNode* nodes;
  double x, y, z;
  float rough;  // what float32 may be off about a box
};
```
<!-- context:end -->

## Connections
- [[dot-patches()_1]] - `references` [EXTRACTED]
- [[Batch]] - `references` [EXTRACTED]
- [[Piece_2]] - `references` [EXTRACTED]
- [[PieceNode]] - `references` [EXTRACTED]
- [[TrimNode]] - `references` [EXTRACTED]
- [[TrimSide]] - `references` [EXTRACTED]
- [[View]] - `references` [EXTRACTED]
- [[brick_patch.h]] - `contains` [EXTRACTED]
- [[build_all()]] - `references` [EXTRACTED]
- [[build_tree()]] - `references` [EXTRACTED]
- [[each_piece()]] - `references` [EXTRACTED]
- [[grow()_1]] - `references` [EXTRACTED]
- [[inside_trim()]] - `references` [EXTRACTED]
- [[nodes_6]] - `defines` [EXTRACTED]
- [[patch_foot()]] - `references` [EXTRACTED]
- [[patches_of()_1]] - `references` [EXTRACTED]
- [[pieces_14]] - `defines` [EXTRACTED]
- [[rough]] - `defines` [EXTRACTED]
- [[sides_4]] - `defines` [EXTRACTED]
- [[tree_3]] - `defines` [EXTRACTED]
- [[x_23]] - `defines` [EXTRACTED]
- [[y_19]] - `defines` [EXTRACTED]
- [[z_21]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_60