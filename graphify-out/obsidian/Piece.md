---
source_file: "include/fieldgeom/brep/bezier.h"
type: "code"
community: "Community 6"
location: "L25"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_6
---

# Piece

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::Piece` · in [[bezier.h]] · [include/fieldgeom/brep/bezier.h:25](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/bezier.h:25)

```cpp
struct Piece {
  std::uint32_t first = 0;  // its control points are number first to first + degree
  std::uint32_t degree = 1;
  bool rational = false;  // false: every weight is exactly 1
  Box3 box;               // contains the piece
};
```
<!-- context:end -->

## Connections
- [[Box3]] - `references` [EXTRACTED]
- [[PieceCurve]] - `references` [EXTRACTED]
- [[add_box()]] - `references` [EXTRACTED]
- [[bezier.h]] - `contains` [EXTRACTED]
- [[box_17]] - `defines` [EXTRACTED]
- [[degree_2]] - `defines` [EXTRACTED]
- [[first_9]] - `defines` [EXTRACTED]
- [[rational_1]] - `defines` [EXTRACTED]
- [[stationary()]] - `references` [EXTRACTED]
- [[uint32_t_49]] - `references` [EXTRACTED]
- [[way_at()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_6