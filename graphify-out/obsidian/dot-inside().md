---
source_file: "include/fieldgeom/brep/patch.h"
type: "code"
community: "Community 56"
location: "L119"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_56
---

# .inside()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchFace::inside` · in [[patch.h]] · [include/fieldgeom/brep/patch.h:119](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/patch.h:119)

```cpp
  // Is the surface's point at (u, v) inside the face? Maybe: too close to the boundary to tell.
  Tri inside(double u, double v) const;
```
<!-- context:end -->

## Connections
- [[PatchFace]] - `method` [EXTRACTED]
- [[PatchFacebuild()]] - `calls` [EXTRACTED]
- [[PatchFacefinish()]] - `calls` [EXTRACTED]
- [[PatchFacemiddle()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_56