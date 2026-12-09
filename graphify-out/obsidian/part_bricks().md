---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 217"
location: "L888"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_217
---

# part_bricks()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:888](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:888)

```cpp
Bricks part_bricks(const Bricks& whole, int level, std::size_t part) {
  Bricks b;
  const std::vector<std::uint32_t> end = word_ends(whole);
  if (!can_split(whole, level) || part >= (std::size_t{1} << (3 * level)) ||
      (end.empty() && !whole.cells.empty())) {
    return b;
  }
  b.shape = whole.shape;
  b.shape.grid_level = level;  // the part's own entry, and the octree of the whole below it
  b.slack = whole.slack;
  b.set = whole.set;
  b.tables = whole.tables;
  b.fine = whole.fine;
  // Everywhere else a brick without a list: a point there is left to the whole.
  brick::Cell none{};
  none.first = brick::kTooLong;
  none.side = brick::kAllRedo;
  b.cells.push_back(none);
  b.grid.assign(std::size_t{1} << (3 * level), brick::kLeafBit);
  constexpr std::uint32_t kNotYet = 0xFFFFFFFFU;
  std::vector<std::uint32_t> moved(whole.cells.size(), kNotYet);
  const auto copy = [&](const auto& self, std::uint32_t entry) -> std::uint32_t {
    if ((entry & brick::kLeafBit) != 0U) {
      const std::uint32_t c = entry & ~brick::kLeafBit;
      if (moved[c] == kNotYet) {
        brick::Cell cell = whole.cells[c];
        if (cell.side != brick::kAllRedo) {
          const auto first = static_cast<std::uint32_t>(b.words.size());
          b.words.insert(b.words.end(), whole.words.begin() + cell.first,
                         whole.words.begin() + end[c]);
          cell.first = first;
        }
        moved[c] = static_cast<std::uint32_t>(b.cells.size());
        b.cells.push_back(cell);
      }
      return brick::kLeafBit | moved[c];
    }
    const auto at = static_cast<std::uint32_t>(b.nodes.size());
    b.nodes.resize(b.nodes.size() + 8);
    for (std::uint32_t i = 0; i < 8; ++i) {
      const std::uint32_t to = self(self, whole.nodes[entry + i]);
      b.nodes[at + i] = to;
    }
    return at;
  };
  // A part is numbered as the grid of its level is laid out.
  b.grid[part] = copy(copy, entry_of(whole, level, part));
  return b;
}
```
<!-- context:end -->

## Connections
- [[Bricks]] - `references` [EXTRACTED]
- [[bricks_build.cpp]] - `contains` [EXTRACTED]
- [[can_split()]] - `calls` [EXTRACTED]
- [[entry_of()]] - `calls` [EXTRACTED]
- [[size_t_23]] - `references` [EXTRACTED]
- [[split_bricks()]] - `calls` [EXTRACTED]
- [[word_ends()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_217