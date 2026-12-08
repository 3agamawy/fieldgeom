---
source_file: "include/fieldgeom/brep/face_set.h"
type: "code"
community: "Community 17"
location: "L71"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_17
---

# FaceSetQuery

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::FaceSetQuery` · in [[face_set.h]] · [include/fieldgeom/brep/face_set.h:71](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/face_set.h:71)

```cpp
struct FaceSetQuery {
  bool hierarchy = true;  // false: test every face, for checking the hierarchy against
  bool rays_only =
      false;         // true: take the sign from rays alone, for checking the other rule against
  bool walk = true;  // false: do not walk to another point for the sign
};
```
<!-- context:end -->

## Connections
- [[FaceSeteval()]] - `references` [EXTRACTED]
- [[FaceSeton_crossing_surface()]] - `references` [EXTRACTED]
- [[face_set.h]] - `contains` [EXTRACTED]
- [[hierarchy]] - `defines` [EXTRACTED]
- [[rays_only]] - `defines` [EXTRACTED]
- [[walk_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_17