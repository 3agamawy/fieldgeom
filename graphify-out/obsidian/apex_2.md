---
source_file: "src/brep/face_set_data.h"
type: "code"
community: "Community 318"
location: "L108"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_318
---

# apex

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_data.h]] · [src/brep/face_set_data.h:108](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_data.h:108)

```cpp
  // Cone: whether the apex belongs to the face, decided once from how often the boundary goes
  // around the axis, and how near the boundary comes to the apex. A point of the surface nearer
  // to the apex than `apex_clear` is on the apex's side.
  Tri apex = Tri::Maybe;
```
<!-- context:end -->

## Connections
- [[PFace]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_318