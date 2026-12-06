---
source_file: "src/brep/face_set_data.h"
type: "code"
community: "Assembly Reader"
location: "L47"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Assembly_Reader
---

# normal

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_data.h]] · [src/brep/face_set_data.h:47](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_data.h:47)

```cpp
  // The sum of the outward normals of the faces around the vertex, each weighted by the angle
  // the face takes up there. A point whose nearest surface point is this vertex is outside
  // exactly when it lies on the side this vector points to.
  IVec3 normal;
```
<!-- context:end -->

## Connections
- [[PVertex]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Assembly_Reader