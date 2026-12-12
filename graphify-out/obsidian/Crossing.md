---
source_file: "include/fieldgeom/brep/bezier.h"
type: "code"
community: "Community 283"
location: "L78"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_283
---

# Crossing

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::Crossing` · in [[bezier.h]] · [include/fieldgeom/brep/bezier.h:78](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/bezier.h:78)

```cpp
struct Crossing {
  IVec3 at;  // contains the place
  // Exactly one crossing lies there, strictly inside a piece, and the curve passes through the
  // plane. Otherwise the place may hold any number of crossings, or none.
  bool certain = false;
  std::uint32_t piece = 0;  // the piece it was found on
};
```
<!-- context:end -->

## Connections
- [[IVec3]] - `references` [EXTRACTED]
- [[at_21]] - `defines` [EXTRACTED]
- [[bezier.h]] - `contains` [EXTRACTED]
- [[certain_1]] - `defines` [EXTRACTED]
- [[piece_12]] - `defines` [EXTRACTED]
- [[uint32_t_64]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_283