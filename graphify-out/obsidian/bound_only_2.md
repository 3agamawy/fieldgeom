---
source_file: "include/fieldgeom/brep/face_set.h"
type: "code"
community: "Assembly Reader"
location: "L27"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Assembly_Reader
---

# bound_only

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set.h]] · [include/fieldgeom/brep/face_set.h:27](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/face_set.h:27)

```cpp
  std::uint32_t faces = 0;       // faces of the solid
  std::uint32_t exact = 0;       // evaluated exactly
  std::uint32_t bound_only = 0;  // not evaluated: only a box that contains the face is known
```
<!-- context:end -->

## Connections
- [[FaceSetInfo]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Assembly_Reader