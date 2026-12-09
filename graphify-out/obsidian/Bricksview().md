---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 234"
location: "L826"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_234
---

# Bricks::view()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::Bricks::view` · in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:826](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:826)

```cpp
brick::View Bricks::view() const {
  brick::View v = shape;
  v.grid = grid.data();
  v.nodes = nodes.data();
  v.cells = cells.data();
  v.words = words.data();
  v.fine = fine.get();
  v.patches = tables == nullptr ? brick::Patches{} : patches_of(*tables);
  return v;
}
```
<!-- context:end -->

## Connections
- [[dot-data()]] - `calls` [EXTRACTED]
- [[Bricks]] - `method` [EXTRACTED]
- [[View_11]] - `references` [EXTRACTED]
- [[bricks_build.cpp]] - `contains` [EXTRACTED]
- [[patches_of()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_234