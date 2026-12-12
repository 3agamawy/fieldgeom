---
source_file: "src/view/witness.cpp"
type: "code"
community: "Community 246"
location: "L597"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_246
---

# dirty_boxes()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[witness.cpp]] · [src/view/witness.cpp:597](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/witness.cpp:597)

```cpp
std::vector<Box3> dirty_boxes(const compile::Program& before, const compile::Program& after,
                              double margin) {
  std::vector<Box3> out;
  const auto everything = [&] {
    out.assign(1, grown(hull(before.bounds, after.bounds), margin));
    return out;
  };
  // The pieces the two programs share. A piece is looked for at its own place first, which is
  // where it stands when only sizes changed, and then among the pieces of its node.
  std::vector<std::uint32_t> piece_before(before.leaves.size(), Shapes::kNoPiece);
  std::vector<std::uint32_t> piece_after(after.leaves.size(), Shapes::kNoPiece);
  std::multimap<std::pair<std::uint64_t, std::uint32_t>, std::uint32_t> by_node;
  for (std::uint32_t i = 0; i < before.leaves.size(); ++i) {
    if (i < after.leaves.size() && same_piece(before, before.leaves[i], after, after.leaves[i])) {
      piece_before[i] = i;
      piece_after[i] = i;
    } else {
      by_node.emplace(std::pair{before.leaves[i].source.v, before.leaves[i].instance}, i);
    }
  }
  for (std::uint32_t j = 0; j < after.leaves.size(); ++j) {
    if (piece_after[j] != Shapes::kNoPiece) continue;
    const compile::Leaf& b = after.leaves[j];
    const auto [first, last] = by_node.equal_range(std::pair{b.source.v, b.instance});
    for (auto it = first; it != last; ++it) {
      if (piece_before[it->second] != Shapes::kNoPiece) continue;
      if (!same_piece(before, before.leaves[it->second], after, b)) continue;
      piece_before[it->second] = it->second;
      piece_after[j] = it->second;
      break;
    }
  }
  // A piece that only one of them has, or has differently, can change the shape inside its own
  // box and nowhere else, as long as the two programs are the same expression once such pieces
  // are taken for nothing: a union with nothing and a cut by nothing change no point. An offset
  // carries a change beyond the box of its piece, so with one nothing is concluded.
  bool lone = false;
  for (std::uint32_t i = 0; i < before.leaves.size(); ++i) {
    if (piece_before[i] != Shapes::kNoPiece) continue;
    lone = true;
    Box3 box = before.leaves[i].bounds;
    if (i < after.leaves.size() && piece_after[i] == Shapes::kNoPiece) {
      // The piece changed in place: one box for where it was and where it is.
      box = hull(box, after.leaves[i].bounds);
      piece_after[i] = Shapes::kChanged;
    }
    if (!box.is_finite()) return everything();
    out.push_back(grown(box, margin));
  }
  for (std::uint32_t j = 0; j < after.leaves.size(); ++j) {
    if (piece_after[j] == Shapes::kChanged) {
      piece_after[j] = Shapes::kNoPiece;
      continue;
    }
    if (piece_after[j] != Shapes::kNoPiece) continue;
    lone = true;
    if (!after.leaves[j].bounds.is_finite()) return everything();
    out.push_back(grown(after.leaves[j].bounds, margin));
  }
  for (const compile::Program* p : {&before, &after}) {
    for (const compile::Instr& in : p->tape) {
      const bool plain = in.op == compile::Op::Leaf || in.op == compile::Op::Min ||
                         in.op == compile::Op::Max || in.op == compile::Op::Neg;
      if (in.op == compile::Op::MinRange || in.op == compile::Op::MaxRange) return everything();
      if (lone && !plain) return everything();
    }
  }
  Shapes shapes;
  if (shapes.root(before, piece_before) != shapes.root(after, piece_after)) return everything();
  return out;
}
```
<!-- context:end -->

## Connections
- [[dot-is_finite()]] - `calls` [INFERRED]
- [[Box3]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[grown()_3]] - `calls` [EXTRACTED]
- [[same_piece()]] - `calls` [EXTRACTED]
- [[vector_79]] - `references` [EXTRACTED]
- [[witness.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_246