---
source_file: "src/brep/face_set_data.h"
type: "code"
community: "Diagnostics Test Helpers"
location: "L50"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Test_Helpers
---

# PEdge

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PEdge` · in [[face_set_data.h]] · [src/brep/face_set_data.h:50](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_data.h:50)

```cpp
struct PEdge {
  Stretch st;
  std::uint32_t v0 = kNoIndex;                   // the vertex where the stretch starts
  std::uint32_t v1 = kNoIndex;                   // and where it ends
  std::uint32_t face[2] = {kNoIndex, kNoIndex};  // the faces that use it
  std::uint8_t uses = 0;
  bool seam = false;  // used twice by one face: it lies inside that face and bounds nothing
};
```
<!-- context:end -->

## Connections
- [[FaceSetData]] - `references` [EXTRACTED]
- [[Stretch]] - `references` [EXTRACTED]
- [[cross_edge()]] - `references` [EXTRACTED]
- [[edge_sign()]] - `references` [EXTRACTED]
- [[face_12]] - `defines` [EXTRACTED]
- [[face_set_data.h]] - `contains` [EXTRACTED]
- [[seam]] - `defines` [EXTRACTED]
- [[st_1]] - `defines` [EXTRACTED]
- [[uint32_t_20]] - `references` [EXTRACTED]
- [[uint8_t_2]] - `references` [EXTRACTED]
- [[uses_1]] - `defines` [EXTRACTED]
- [[v0_2]] - `defines` [EXTRACTED]
- [[v1_2]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostics_Test_Helpers