---
source_file: "include/fieldgeom/query/curvature.h"
type: "code"
community: "Community 56"
location: "L86"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_56
---

# FaceFoot

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::query::FaceFoot` · in [[querycurvature.h]] · [include/fieldgeom/query/curvature.h:86](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/query/curvature.h:86)

```cpp
// The place of the face's whole, untrimmed surface next to p, in world axes, and the surface's
// normal there (either of its two).
struct FaceFoot {
  bool found = false;
  Vec3 point;
  Vec3 normal;
};
```
<!-- context:end -->

## Connections
- [[Vec3]] - `references` [EXTRACTED]
- [[foot()_4]] - `references` [EXTRACTED]
- [[found_14]] - `defines` [EXTRACTED]
- [[normal_13]] - `defines` [EXTRACTED]
- [[point_20]] - `defines` [EXTRACTED]
- [[querycurvature.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_56