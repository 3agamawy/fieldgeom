---
source_file: "src/api/gpu_evaluator.cpp"
type: "code"
community: "Community 200"
location: "L81"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_200
---

# table_bytes()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gpu_evaluator.cpp]] · [src/api/gpu_evaluator.cpp:81](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.cpp:81)

```cpp
// The bytes the tables of the bricks take on the card, at most.
std::size_t table_bytes(const brep::brick::Tables& t) {
  return sizeof(brep::brick::FaceT<double>) * t.faces.size() +
         sizeof(brep::brick::CurveT<double>) * t.curves.size() +
         sizeof(brep::brick::UseT<double>) * t.uses.size() + 4 * t.face_at.size() +
         sizeof(brep::brick::Piece) * t.pieces.size() +
         sizeof(brep::brick::PieceNode) * t.piece_tree.size() +
         sizeof(brep::brick::TrimSide) * t.trim_sides.size() +
         sizeof(brep::brick::TrimNode) * t.trim_nodes.size() + sizeof(brep::brick::Fine) +
         (std::size_t{64} << 10);
}
```
<!-- context:end -->

## Connections
- [[dot-in_parts()]] - `calls` [EXTRACTED]
- [[Tables_3]] - `references` [EXTRACTED]
- [[gpu_evaluator.cpp]] - `contains` [EXTRACTED]
- [[size_t_20]] - `references` [EXTRACTED]
- [[size_t_21]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_200