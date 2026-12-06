---
source_file: "include/fieldgeom/brep/face_set.h"
type: "code"
community: "Community 161"
location: "L59"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_161
---

# sign_by

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set.h]] · [include/fieldgeom/brep/face_set.h:59](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/face_set.h:59)

```cpp
  Vec3 gradient;                  // unit vector: the direction in which the distance grows
  std::uint32_t face = kNoIndex;  // the nearest face: an index into Model::faces
  SignBy sign_by = SignBy::None;
```
<!-- context:end -->

## Connections
- [[FaceSetSample]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_161