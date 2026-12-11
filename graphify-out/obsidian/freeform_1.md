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

# freeform

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set.h]] · [include/fieldgeom/brep/face_set.h:31](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/face_set.h:31)

```cpp
  std::uint32_t model_faces = 0;  // faces of the whole model: an answer's face number is below this
  std::uint32_t exact = 0;        // evaluated
  std::uint32_t freeform = 0;     // of those, the ones evaluated as patches (brep/patch.h)
```
<!-- context:end -->

## Connections
- [[FaceSetInfo]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_264