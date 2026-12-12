---
source_file: "include/fieldgeom/brep/curvature.h"
type: "code"
community: "Community 56"
location: "L55"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_56
---

# SurfaceFoot

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::SurfaceFoot` · in [[brepcurvature.h]] · [include/fieldgeom/brep/curvature.h:55](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/curvature.h:55)

```cpp
// The place of an untrimmed surface next to p, and the surface's normal there (either of the two).
struct SurfaceFoot {
  bool found = false;
  Vec3 point;
  Vec3 normal;
};
```
<!-- context:end -->

## Connections
- [[Vec3]] - `references` [EXTRACTED]
- [[brepcurvature.h]] - `contains` [EXTRACTED]
- [[foot_on()_1]] - `references` [EXTRACTED]
- [[found_15]] - `defines` [EXTRACTED]
- [[normal_14]] - `defines` [EXTRACTED]
- [[point_20]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_56