---
source_file: "src/view/witness.cpp"
type: "code"
community: "Community 246"
location: "L199"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_246
---

# near_another_face()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[witness.cpp]] · [src/view/witness.cpp:199](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/witness.cpp:199)

```cpp
// One entry per witness. 1: a witness of another face is near, in its own block or in one of the
// 26 blocks around it. Only such a witness is asked for the ends of its piece: the field is not
// asked about the others, which are most of them. The face is the one the field named when the
// witness was made, not the one a witness on an edge took later: so the answer is the same for
// a cache from nothing and for one that kept some of its witnesses over an edit.
std::vector<std::uint8_t> near_another_face(const std::vector<Witness>& points) {
  struct Faces {
    eval::PatchId one;
    bool more = false;
  };
  std::unordered_map<Cell, Faces, BlockHash> blocks;
  blocks.reserve(points.size() / 2 + 1);
  for (const Witness& w : points) {
    const auto [it, added] = blocks.try_emplace(block_of(w.cell), Faces{w.named, false});
    if (!added && it->second.one != w.named) it->second.more = true;
  }
  std::unordered_map<Cell, std::uint8_t, BlockHash> near;
  near.reserve(blocks.size());
  for (const auto& [block, faces] : blocks) {
    bool other = faces.more;
    for (int a = -1; a <= 1 && !other; ++a) {
      for (int b = -1; b <= 1 && !other; ++b) {
        for (int d = -1; d <= 1 && !other; ++d) {
          const auto it = blocks.find(Cell{block.i + a, block.j + b, block.k + d});
          other = it != blocks.end() && (it->second.more || it->second.one != faces.one);
        }
      }
    }
    near.emplace(block, other ? std::uint8_t{1} : std::uint8_t{0});
  }
  std::vector<std::uint8_t> out(points.size());
  for (std::size_t n = 0; n < points.size(); ++n) out[n] = near.at(block_of(points[n].cell));
  return out;
}
```
<!-- context:end -->

## Connections
- [[Witness_4]] - `references` [EXTRACTED]
- [[block_of()]] - `calls` [EXTRACTED]
- [[find_ends()]] - `calls` [EXTRACTED]
- [[refill()_1]] - `calls` [EXTRACTED]
- [[uint8_t_14]] - `references` [EXTRACTED]
- [[vector_79]] - `references` [EXTRACTED]
- [[witness.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_246