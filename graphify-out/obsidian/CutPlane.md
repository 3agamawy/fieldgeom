---
source_file: "include/fieldgeom/view/direct.h"
type: "code"
community: "Community 28"
location: "L80"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_28
---

# CutPlane

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::view::CutPlane` · in [[direct.h]] · [include/fieldgeom/view/direct.h:80](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/view/direct.h:80)

```cpp
// A flat cut through the shape, for one picture. What lies on the side the normal points to is
// taken away: the picture is of the points x of the shape with dot(normal, x) <= offset.
struct CutPlane {
  Vec3 normal;  // of unit length
  double offset = 0.0;
};
```
<!-- context:end -->

## Connections
- [[DirectOptions]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[direct.h]] - `contains` [EXTRACTED]
- [[judge()]] - `references` [EXTRACTED]
- [[normal_7]] - `defines` [EXTRACTED]
- [[offset_2]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_28