---
source_file: "include/fieldgeom/brep/patch.h"
type: "code"
community: "Community 312"
location: "L65"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_312
---

# SurfacePoint

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::SurfacePoint` · in [[patch.h]] · [include/fieldgeom/brep/patch.h:65](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/patch.h:65)

```cpp
struct SurfacePoint {
  Vec3 at;
  Vec3 u;  // the first and second derivatives
  Vec3 v;
  Vec3 uu;
  Vec3 uv;
  Vec3 vv;
};
```
<!-- context:end -->

## Connections
- [[Vec3]] - `references` [EXTRACTED]
- [[at_24]] - `defines` [EXTRACTED]
- [[divided()]] - `references` [EXTRACTED]
- [[patch.h]] - `contains` [EXTRACTED]
- [[point_at()_1]] - `references` [EXTRACTED]
- [[u_5]] - `defines` [EXTRACTED]
- [[uu_2]] - `defines` [EXTRACTED]
- [[uv_3]] - `defines` [EXTRACTED]
- [[v_10]] - `defines` [EXTRACTED]
- [[vv_2]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_312