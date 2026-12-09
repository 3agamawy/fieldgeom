---
source_file: "include/fieldgeom/brep/brick_patch.h"
type: "code"
community: "Community 346"
location: "L82"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_346
---

# kAtEdge

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_patch.h]] · [include/fieldgeom/brep/brick_patch.h:82](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_patch.h:82)

```cpp
  kNotHere = 0,   // the nearest place is outside the face: an edge is nearer
  kHere = 1,      // it is inside
  kAtEdge = 2,    // it is so close to the boundary that an edge is as near
```
<!-- context:end -->

## Connections
- [[Told]] - `case_of` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_346