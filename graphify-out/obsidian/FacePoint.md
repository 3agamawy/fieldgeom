---
source_file: "tests/brep_support.h"
type: "code"
community: "Community 175"
location: "L301"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_175
---

# FacePoint

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::test::FacePoint` · in [[brep_support.h]] · [tests/brep_support.h:301](vscode://file/C:/Users/3agamawy/fieldgeom/tests/brep_support.h:301)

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
- [[face_11]] - `defines` [EXTRACTED]
- [[normal_5]] - `defines` [EXTRACTED]
- [[on_edge]] - `defines` [EXTRACTED]
- [[point_4]] - `defines` [EXTRACTED]
- [[surface_point()]] - `references` [EXTRACTED]
- [[uint32_t_25]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_175