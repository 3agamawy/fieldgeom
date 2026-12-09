---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 157"
location: "L993"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_157
---

# Bricks::bytes()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::Bricks::bytes` · in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:993](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:993)

```cpp
std::size_t Bricks::bytes() const {
  return 4 * (grid.size() + nodes.size() + words.size()) + sizeof(brick::Cell) * cells.size() +
         (tables == nullptr ? 0 : sizeof(brick::Piece) * tables->pieces.size());
}
```
<!-- context:end -->

## Connections
- [[Bricks]] - `method` [EXTRACTED]
- [[bricks_build.cpp]] - `contains` [EXTRACTED]
- [[size_t_11]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_157