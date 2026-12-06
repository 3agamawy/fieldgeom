---
source_file: "tests/brep_support.h"
type: "code"
community: "Exchange-File Records"
location: "L251"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Exchange-File_Records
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
- [[cover_1]] - `defines` [EXTRACTED]
- [[face_cloud()]] - `references` [EXTRACTED]
- [[nearest_face()]] - `references` [EXTRACTED]
- [[points_4]] - `defines` [EXTRACTED]
- [[solid_points()]] - `references` [EXTRACTED]
- [[vector_37]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Exchange-File_Records