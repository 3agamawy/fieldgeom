---
source_file: "include/fieldgeom/brep/face_set.h"
type: "code"
community: "Assembly Reader"
location: "L31"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Assembly_Reader
---

# tolerance

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set.h]] · [include/fieldgeom/brep/face_set.h:31](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/face_set.h:31)

```cpp
  bool closed = false;           // every shell is closed, so inside and outside exist
  bool inside_out = false;       // the faces point into the material: read the other way round
  double tolerance = 0.0;        // the largest gap measured in the solid, in mm
```
<!-- context:end -->

## Connections
- [[FaceSetInfo]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Assembly_Reader