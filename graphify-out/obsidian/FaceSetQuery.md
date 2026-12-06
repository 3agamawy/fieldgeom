---
source_file: "include/fieldgeom/brep/face_set.h"
type: "code"
community: "Product Readiness and Identity"
location: "L62"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# FaceSetQuery

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::FaceSetQuery` · in [[face_set.h]] · [include/fieldgeom/brep/face_set.h:62](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/face_set.h:62)

```cpp
struct FaceSetQuery {
  bool hierarchy = true;  // false: test every face, for checking the hierarchy against
  bool rays_only =
      false;  // true: take the sign from rays alone, for checking the other rule against
};
```
<!-- context:end -->

## Connections
- [[FaceSeteval()]] - `references` [EXTRACTED]
- [[face_set.h]] - `contains` [EXTRACTED]
- [[hierarchy]] - `defines` [EXTRACTED]
- [[rays_only]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Product_Readiness_and_Identity