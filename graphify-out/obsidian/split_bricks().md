---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 217"
location: "L938"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_217
---

# split_bricks()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:938](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:938)

```cpp
std::vector<Bricks> split_bricks(const Bricks& whole, int level) {
  std::vector<Bricks> out;
  if (!can_split(whole, level) || (word_ends(whole).empty() && !whole.cells.empty())) {
    return out;
  }
  for (std::size_t k = 0; k < (std::size_t{1} << (3 * level)); ++k) {
    out.push_back(part_bricks(whole, level, k));
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[Bricks]] - `references` [EXTRACTED]
- [[bricks_build.cpp]] - `contains` [EXTRACTED]
- [[can_split()]] - `calls` [EXTRACTED]
- [[part_bricks()]] - `calls` [EXTRACTED]
- [[vector_116]] - `references` [EXTRACTED]
- [[word_ends()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_217