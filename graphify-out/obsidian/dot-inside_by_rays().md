---
source_file: "include/fieldgeom/brep/face_set.h"
type: "code"
community: "Community 17"
location: "L102"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_17
---

# .inside_by_rays()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::FaceSet::inside_by_rays` · in [[face_set.h]] · [include/fieldgeom/brep/face_set.h:102](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/face_set.h:102)

```cpp
  // Is p inside the solid, by counting crossings along rays alone? This does not use any face
  // normal. Maybe: no ray gave an answer. A ray that may meet a freeform face gives none.
  Tri inside_by_rays(const Vec3& p) const;
```
<!-- context:end -->

## Connections
- [[FaceSet_1]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_17