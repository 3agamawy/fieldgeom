---
source_file: "include/fieldgeom/brep/face_set.h"
type: "code"
community: "Assembly Reader"
location: "L32"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Assembly_Reader
---

# bounds

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set.h]] · [include/fieldgeom/brep/face_set.h:32](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/face_set.h:32)

```cpp
  bool inside_out = false;       // the faces point into the material: read the other way round
  double tolerance = 0.0;        // the largest gap measured in the solid, in mm
  Box3 bounds;                   // contains the whole surface. Infinite when a face has no box
```
<!-- context:end -->

## Connections
- [[FaceSetInfo]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Assembly_Reader