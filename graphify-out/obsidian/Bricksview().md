---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 170"
location: "L1265"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_170
---

# Bricks::view()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::Bricks::view` · in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:1265](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:1265)

```cpp
brick::View Bricks::view() const {
  brick::View v{};
  v.grid = grid.data();
  v.nodes = nodes.data();
  v.cells = cells.data();
  v.words = words.data();
  v.x = low.x;
  v.y = low.y;
  v.z = low.z;
  v.scale = static_cast<double>(1U << brick::kLevels) / side;
  v.grid_level = grid_level;
  v.allow = static_cast<float>(allow);
  v.slack = static_cast<float>(slack);
  return v;
}
```
<!-- context:end -->

## Connections
- [[Bricks]] - `method` [EXTRACTED]
- [[View]] - `references` [EXTRACTED]
- [[bricks_build.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_170