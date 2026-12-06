---
source_file: "tests/brep_support.h"
type: "code"
community: "Community 127"
location: "L251"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_127
---

# FaceCloud

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::test::FaceCloud` · in [[brep_support.h]] · [tests/brep_support.h:251](vscode://file/C:/Users/3agamawy/fieldgeom/tests/brep_support.h:251)

```cpp
struct FaceCloud {
  std::vector<FacePoint> points;
  double cover = 0.0;  // every point of the solid's surface has a sample within this distance
};
```
<!-- context:end -->

## Connections
- [[FacePoint]] - `references` [EXTRACTED]
- [[Loaded]] - `references` [EXTRACTED]
- [[Solid_1]] - `references` [EXTRACTED]
- [[brep_support.h]] - `contains` [EXTRACTED]
- [[cover]] - `defines` [EXTRACTED]
- [[face_cloud()]] - `references` [EXTRACTED]
- [[nearest_face()]] - `references` [EXTRACTED]
- [[points]] - `defines` [EXTRACTED]
- [[solid_points()]] - `references` [EXTRACTED]
- [[vector_11]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_127