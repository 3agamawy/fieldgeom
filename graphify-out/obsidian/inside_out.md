---
source_file: "include/fieldgeom/brep/face_set.h"
type: "code"
community: "Community 264"
location: "L32"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_264
---

# inside_out

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set.h]] · [include/fieldgeom/brep/face_set.h:32](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/face_set.h:32)

```cpp
  bool closed = false;           // every shell is closed, so inside and outside exist
  bool crossing = false;         // the surface was found to pass through itself. Then not `closed`
  bool inside_out = false;       // the faces point into the material: read the other way round
```
<!-- context:end -->

## Connections
- [[FaceSetInfo]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_264