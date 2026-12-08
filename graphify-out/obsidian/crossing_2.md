---
source_file: "include/fieldgeom/brep/face_set.h"
type: "code"
community: "Community 264"
location: "L31"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_264
---

# crossing

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set.h]] · [include/fieldgeom/brep/face_set.h:31](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/face_set.h:31)

```cpp
  std::uint32_t unbounded = 0;   // not even a box. Then no query of this solid has an answer
  bool closed = false;           // every shell is closed, so inside and outside exist
  bool crossing = false;         // the surface was found to pass through itself. Then not `closed`
```
<!-- context:end -->

## Connections
- [[FaceSetInfo]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_264