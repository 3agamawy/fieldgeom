---
source_file: "include/fieldgeom/brep/face_set.h"
type: "code"
community: "Assembly Reader"
location: "L29"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Assembly_Reader
---

# closed

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set.h]] · [include/fieldgeom/brep/face_set.h:29](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/face_set.h:29)

```cpp
  std::uint32_t bound_only = 0;  // not evaluated: only a box that contains the face is known
  std::uint32_t unbounded = 0;   // not even a box. Then no query of this solid has an answer
  bool closed = false;           // every shell is closed, so inside and outside exist
```
<!-- context:end -->

## Connections
- [[FaceSetInfo]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Assembly_Reader