---
source_file: "include/fieldgeom/brep/face_set.h"
type: "code"
community: "Community 264"
location: "L34"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_264
---

# closed

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set.h]] · [include/fieldgeom/brep/face_set.h:34](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/face_set.h:34)

```cpp
  std::uint32_t bound_only = 0;   // not evaluated: only a box that contains the face is known
  std::uint32_t unbounded = 0;    // not even a box. Then no query of this solid has an answer
  bool closed = false;            // every shell is closed, so inside and outside exist
```
<!-- context:end -->

## Connections
- [[FaceSetInfo]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_264