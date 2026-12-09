---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 217"
location: "L830"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_217
---

# word_ends()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:830](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:830)

```cpp
// Where the words of each brick end. They are laid out in the order of the bricks, which
// build_tree() keeps. Empty when they are not.
std::vector<std::uint32_t> word_ends(const Bricks& whole) {
  std::vector<std::uint32_t> end(whole.cells.size(), 0);
  auto next = static_cast<std::uint32_t>(whole.words.size());
  for (std::size_t c = whole.cells.size(); c-- > 0;) {
    const brick::Cell& cell = whole.cells[c];
    if (cell.side == brick::kAllRedo) {
      continue;  // it has none: `first` is a reason
    }
    if (cell.first > next) {
      return {};
    }
    end[c] = next;
    next = cell.first;
  }
  return end;
}
```
<!-- context:end -->

## Connections
- [[Bricks]] - `references` [EXTRACTED]
- [[bricks_build.cpp]] - `contains` [EXTRACTED]
- [[part_bricks()]] - `calls` [EXTRACTED]
- [[part_bytes()]] - `calls` [EXTRACTED]
- [[split_bricks()]] - `calls` [EXTRACTED]
- [[uint32_t_25]] - `references` [EXTRACTED]
- [[vector_116]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_217