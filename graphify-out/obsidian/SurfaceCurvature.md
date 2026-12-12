---
source_file: "include/fieldgeom/brep/curvature.h"
type: "code"
community: "Community 56"
location: "L23"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_56
---

# SurfaceCurvature

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::SurfaceCurvature` · in [[brepcurvature.h]] · [include/fieldgeom/brep/curvature.h:23](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/curvature.h:23)

```cpp
struct SurfaceCurvature {
  bool found = false;
  bool closed_form = false;  // found and false: from the second derivatives at the point
  double k1 = 0.0;           // 1/mm, k1 >= k2
  double k2 = 0.0;
  Vec3 d1;               // of length 1, along the surface: the direction of k1
  Vec3 d2;               // and of k2, square to d1
  Vec3 normal;           // of length 1, square to the surface, on the side of `out`
  const char* why = "";  // not found: why
};
```
<!-- context:end -->

## Connections
- [[Vec3]] - `references` [EXTRACTED]
- [[brepcurvature.h]] - `contains` [EXTRACTED]
- [[closed_form]] - `defines` [EXTRACTED]
- [[curvature()_1]] - `references` [EXTRACTED]
- [[d1_2]] - `defines` [EXTRACTED]
- [[d2_1]] - `defines` [EXTRACTED]
- [[finish()_1]] - `references` [EXTRACTED]
- [[found_12]] - `defines` [EXTRACTED]
- [[k1_1]] - `defines` [EXTRACTED]
- [[k2_1]] - `defines` [EXTRACTED]
- [[none()]] - `references` [EXTRACTED]
- [[normal_11]] - `defines` [EXTRACTED]
- [[why_11]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_56