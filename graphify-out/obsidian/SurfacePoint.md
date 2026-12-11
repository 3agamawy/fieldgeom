---
source_file: "include/fieldgeom/brep/patch.h"
type: "code"
community: "Community 116"
location: "L65"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_116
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
- [[at_3]] - `defines` [EXTRACTED]
- [[divided()]] - `references` [EXTRACTED]
- [[patch.h]] - `contains` [EXTRACTED]
- [[point_at()_1]] - `references` [EXTRACTED]
- [[u]] - `defines` [EXTRACTED]
- [[uu]] - `defines` [EXTRACTED]
- [[uv]] - `defines` [EXTRACTED]
- [[v_2]] - `defines` [EXTRACTED]
- [[vv]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_116