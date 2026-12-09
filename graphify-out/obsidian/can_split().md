---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 217"
location: "L847"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_217
---

# can_split()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:847](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:847)

```cpp
bool can_split(const Bricks& whole, int level) {
  const int grid = whole.shape.grid_level;
  return level >= 1 && level <= grid && whole.nodes.size() >= 8 &&
         whole.grid.size() == (std::size_t{1} << (3 * grid));
}
```
<!-- context:end -->

## Connections
- [[Bricks]] - `references` [EXTRACTED]
- [[bricks_build.cpp]] - `contains` [EXTRACTED]
- [[part_bricks()]] - `calls` [EXTRACTED]
- [[part_bytes()]] - `calls` [EXTRACTED]
- [[split_bricks()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_217