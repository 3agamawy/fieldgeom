---
source_file: "include/fieldgeom/brep/face_set.h"
type: "code"
community: "Assembly Reader"
location: "L30"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Assembly_Reader
---

# inside_out

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set.h]] · [include/fieldgeom/brep/face_set.h:30](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/face_set.h:30)

```cpp
  std::uint32_t unbounded = 0;   // not even a box. Then no query of this solid has an answer
  bool closed = false;           // every shell is closed, so inside and outside exist
  bool inside_out = false;       // the faces point into the material: read the other way round
```
<!-- context:end -->

## Connections
- [[FaceSetInfo]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Assembly_Reader