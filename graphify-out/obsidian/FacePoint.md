---
source_file: "tests/brep_support.h"
type: "code"
community: "Community 69"
location: "L245"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_69
---

# FacePoint

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::test::FacePoint` · in [[brep_support.h]] · [tests/brep_support.h:245](vscode://file/C:/Users/3agamawy/fieldgeom/tests/brep_support.h:245)

```cpp
// ---------------------------------------------------------------------- the faces as clouds
struct FacePoint {
  Vec3 point;
  Vec3 normal;         // of the surface there
  std::uint32_t face;  // index into Model::faces
  bool on_edge;
};
```
<!-- context:end -->

## Connections
- [[FaceCloud]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[brep_support.h]] - `contains` [EXTRACTED]
- [[face_14]] - `defines` [EXTRACTED]
- [[normal_3]] - `defines` [EXTRACTED]
- [[on_edge]] - `defines` [EXTRACTED]
- [[point_7]] - `defines` [EXTRACTED]
- [[surface_point()]] - `references` [EXTRACTED]
- [[uint32_t_28]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_69