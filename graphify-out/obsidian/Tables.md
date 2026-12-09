---
source_file: "include/fieldgeom/brep/brick_tree.h"
type: "code"
community: "Community 66"
location: "L1050"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_66
---

# Tables

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::Tables` · in [[brick_tree.h]] · [include/fieldgeom/brep/brick_tree.h:1050](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_tree.h:1050)

```cpp
// A solid as tables, ready to be cut into bricks.
struct Tables {
  Plan plan{};
  std::vector<FaceT<double>> faces;
  std::vector<CurveT<double>> curves;
  std::vector<UseT<double>> uses;
  std::vector<u32> ends;
  // The same for float32.
  std::vector<FaceT<float>> faces32;
  std::vector<CurveT<float>> curves32;
  std::vector<UseT<float>> uses32;
  std::vector<u32> entries;  // the uses that a cell may list
  std::vector<u32> face_at;  // by a face's name, for Fine (brick_fine.h)
  // The freeform faces (brick_patch.h).
  std::vector<Piece> pieces;
  std::vector<PieceNode> piece_tree;
  std::vector<TrimSide> trim_sides;
  std::vector<TrimNode> trim_nodes;
  View view{};  // all but the four arrays and the grid's level
};
```
<!-- context:end -->

## Connections
- [[CurveT]] - `references` [EXTRACTED]
- [[FaceT]] - `references` [EXTRACTED]
- [[Piece_10]] - `references` [EXTRACTED]
- [[PieceNode]] - `references` [EXTRACTED]
- [[Plan]] - `references` [EXTRACTED]
- [[TrimNode]] - `references` [EXTRACTED]
- [[TrimSide]] - `references` [EXTRACTED]
- [[UseT]] - `references` [EXTRACTED]
- [[View_16]] - `references` [EXTRACTED]
- [[brick_tree.h]] - `contains` [EXTRACTED]
- [[build_all()]] - `references` [EXTRACTED]
- [[curves_3]] - `defines` [EXTRACTED]
- [[curves32]] - `defines` [EXTRACTED]
- [[ends_5]] - `defines` [EXTRACTED]
- [[entries_2]] - `defines` [EXTRACTED]
- [[face_at_1]] - `defines` [EXTRACTED]
- [[faces_15]] - `defines` [EXTRACTED]
- [[faces32]] - `defines` [EXTRACTED]
- [[fine_of()]] - `references` [EXTRACTED]
- [[piece_tree]] - `defines` [EXTRACTED]
- [[pieces_10]] - `defines` [EXTRACTED]
- [[plan_2]] - `defines` [EXTRACTED]
- [[trim_nodes]] - `defines` [EXTRACTED]
- [[trim_sides]] - `defines` [EXTRACTED]
- [[u32]] - `references` [EXTRACTED]
- [[uses_4]] - `defines` [EXTRACTED]
- [[uses32]] - `defines` [EXTRACTED]
- [[vector_105]] - `references` [EXTRACTED]
- [[view_17]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_66