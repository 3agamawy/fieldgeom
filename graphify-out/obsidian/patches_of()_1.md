---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 96"
location: "L757"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_96
---

# patches_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:757](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:757)

```cpp
brick::Patches patches_of(const brick::Tables& t) {
  brick::Patches o = t.view.patches;
  o.pieces = t.pieces.data();
  o.tree = t.piece_tree.data();
  o.sides = t.trim_sides.data();
  o.nodes = t.trim_nodes.data();
  return o;
}
```
<!-- context:end -->

## Connections
- [[Bricksview()]] - `calls` [EXTRACTED]
- [[Patches]] - `references` [EXTRACTED]
- [[Tables_6]] - `references` [EXTRACTED]
- [[bricks_build.cpp]] - `contains` [EXTRACTED]
- [[build_bricks()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_96