---
source_file: "src/brep/face_set_data.h"
type: "code"
community: "Diagnostics Test Helpers"
location: "L41"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Test_Helpers
---

# PVertex

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PVertex` · in [[face_set_data.h]] · [src/brep/face_set_data.h:41](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_data.h:41)

```cpp
struct PVertex {
  Vec3 point;
  // The sum of the outward normals of the faces around the vertex, each weighted by the angle
  // the face takes up there. A point whose nearest surface point is this vertex is outside
  // exactly when it lies on the side this vector points to.
  IVec3 normal;
  bool decided = false;  // false: the sign cannot be taken from this vertex
};
```
<!-- context:end -->

## Connections
- [[FaceSetData]] - `references` [EXTRACTED]
- [[IVec3]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[decided]] - `defines` [EXTRACTED]
- [[face_set_data.h]] - `contains` [EXTRACTED]
- [[normal_2]] - `defines` [EXTRACTED]
- [[point_5]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostics_Test_Helpers