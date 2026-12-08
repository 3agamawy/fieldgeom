---
source_file: "include/fieldgeom/brep/face_set.h"
type: "code"
community: "Community 264"
location: "L63"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_264
---

# face

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set.h]] · [include/fieldgeom/brep/face_set.h:63](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/face_set.h:63)

```cpp
      0.0;        // no surface is nearer than this, and neither is a face that is not evaluated
  Vec3 gradient;  // unit vector: the direction in which the distance grows
  std::uint32_t face = kNoIndex;  // the nearest face: an index into Model::faces
```
<!-- context:end -->

## Connections
- [[FaceSetSample]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_264