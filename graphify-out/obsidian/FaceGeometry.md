---
source_file: "include/fieldgeom/query/curvature.h"
type: "code"
community: "Community 56"
location: "L74"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_56
---

# FaceGeometry

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::query::FaceGeometry` · in [[querycurvature.h]] · [include/fieldgeom/query/curvature.h:74](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/query/curvature.h:74)

```cpp
// The surface a face lies on, from its record. `surface` is in the own frame of the piece.
struct FaceGeometry {
  bool found = false;      // the face has a surface of its own that can be asked
  bool piece = false;      // `leaf` and `face` are set, with a surface or without
  std::uint32_t leaf = 0;  // index into Program::leaves
  std::uint32_t face = 0;  // the face of that piece
  brep::FaceSurface surface;
  const char* why = "";
};
```
<!-- context:end -->

## Connections
- [[FaceSurface]] - `references` [EXTRACTED]
- [[face_40]] - `defines` [EXTRACTED]
- [[face_geometry()]] - `references` [EXTRACTED]
- [[foot()_4]] - `references` [EXTRACTED]
- [[found_15]] - `defines` [EXTRACTED]
- [[leaf_21]] - `defines` [EXTRACTED]
- [[piece_13]] - `defines` [EXTRACTED]
- [[querycurvature.h]] - `contains` [EXTRACTED]
- [[surface_27]] - `defines` [EXTRACTED]
- [[uint32_t_95]] - `references` [EXTRACTED]
- [[why_12]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_56