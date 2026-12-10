---
source_file: "include/fieldgeom/brep/patch.h"
type: "code"
community: "Community 158"
location: "L92"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_158
---

# PatchCrossing

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchCrossing` · in [[patch.h]] · [include/fieldgeom/brep/patch.h:92](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/patch.h:92)

```cpp
// A place where a ray passes through a freeform surface.
struct PatchCrossing {
  double t = 0.0;  // how far along the ray
  Vec3 at;
  int side = 0;      // +1: the ray goes to the side the surface's normal points to. -1: it comes
                     // from there
  Tri in = Tri::No;  // is the place inside the face
};
```
<!-- context:end -->

## Connections
- [[dot-leaf()_3]] - `references` [EXTRACTED]
- [[dot-run()_13]] - `references` [EXTRACTED]
- [[Look]] - `references` [EXTRACTED]
- [[PatchFacecrossings()]] - `references` [EXTRACTED]
- [[Scratch_1]] - `references` [EXTRACTED]
- [[Tri]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[at_10]] - `defines` [EXTRACTED]
- [[in_3]] - `defines` [EXTRACTED]
- [[patch.h]] - `contains` [EXTRACTED]
- [[side_10]] - `defines` [EXTRACTED]
- [[t_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_158