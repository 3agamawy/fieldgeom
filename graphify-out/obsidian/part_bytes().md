---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 217"
location: "L949"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_217
---

# part_bytes()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:949](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:949)

```cpp
std::vector<std::size_t> part_bytes(const Bricks& whole, int level) {
  std::vector<std::size_t> out;
  const std::vector<std::uint32_t> end = word_ends(whole);
  if (!can_split(whole, level) || (end.empty() && !whole.cells.empty())) {
    return out;
  }
  // A brick that more entries reach is counted for each: so this is at most.
  const auto bytes = [&](const auto& self, std::uint32_t entry) -> std::size_t {
    if ((entry & brick::kLeafBit) != 0U) {
      const brick::Cell& cell = whole.cells[entry & ~brick::kLeafBit];
      const std::size_t words =
          cell.side == brick::kAllRedo ? 0 : end[entry & ~brick::kLeafBit] - cell.first;
      return sizeof(brick::Cell) + 4 * words;
    }
    std::size_t sum = 4 * 8;
    for (std::uint32_t i = 0; i < 8; ++i) {
      sum += self(self, whole.nodes[entry + i]);
    }
    return sum;
  };
  out.assign(std::size_t{1} << (3 * level),
             4 * (std::size_t{1} << (3 * level)) + sizeof(brick::Cell));
  for (std::size_t k = 0; k < out.size(); ++k) {
    out[k] += bytes(bytes, entry_of(whole, level, k));
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[Bricks]] - `references` [EXTRACTED]
- [[bricks_build.cpp]] - `contains` [EXTRACTED]
- [[can_split()]] - `calls` [EXTRACTED]
- [[entry_of()]] - `calls` [EXTRACTED]
- [[size_t_23]] - `references` [EXTRACTED]
- [[vector_117]] - `references` [EXTRACTED]
- [[word_ends()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_217