---
source_file: "include/fieldgeom/brep/face_set.h"
type: "code"
community: "Product Readiness and Identity"
location: "L64"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# rays_only

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set.h]] · [include/fieldgeom/brep/face_set.h:64](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/face_set.h:64)

```cpp
  bool hierarchy = true;  // false: test every face, for checking the hierarchy against
  bool rays_only =
      false;  // true: take the sign from rays alone, for checking the other rule against
```
<!-- context:end -->

## Connections
- [[FaceSetQuery]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Product_Readiness_and_Identity