---
source_file: "include/fieldgeom/brep/brick_patch.h"
type: "code"
community: "Community 346"
location: "L79"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_346
---

# Told

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::Told` · in [[brick_patch.h]] · [include/fieldgeom/brep/brick_patch.h:79](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_patch.h:79)

```cpp
enum Told : int {
  kNotHere = 0,   // the nearest place is outside the face: an edge is nearer
  kHere = 1,      // it is inside
  kAtEdge = 2,    // it is so close to the boundary that an edge is as near
  kEdgeOpen = 3,  // it is close to the boundary, and it matters
  kOpenPiece = 4  // not proven to be the nearest
};
```
<!-- context:end -->

## Connections
- [[brick_patch.h]] - `contains` [EXTRACTED]
- [[kAtEdge]] - `case_of` [EXTRACTED]
- [[kEdgeOpen]] - `case_of` [EXTRACTED]
- [[kHere]] - `case_of` [EXTRACTED]
- [[kNotHere]] - `case_of` [EXTRACTED]
- [[kOpenPiece]] - `case_of` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_346