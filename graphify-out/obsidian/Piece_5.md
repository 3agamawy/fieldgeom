---
source_file: "src/feature/edit.cpp"
type: "code"
community: "Community 172"
location: "L44"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_172
---

# Piece

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[edit.cpp]] · [src/feature/edit.cpp:44](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/edit.cpp:44)

```cpp
// One round piece between two points of an axis: a cylinder, or a cone when the radii differ.
struct Piece {
  Vec3 from;
  Vec3 to;
  double r_from = 0.0;
  double r_to = 0.0;
};
```
<!-- context:end -->

## Connections
- [[Pieces_1]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[edit.cpp]] - `contains` [EXTRACTED]
- [[from_3]] - `defines` [EXTRACTED]
- [[placed()_1]] - `references` [EXTRACTED]
- [[primitive()]] - `references` [EXTRACTED]
- [[r_from]] - `defines` [EXTRACTED]
- [[r_to]] - `defines` [EXTRACTED]
- [[to_2]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_172