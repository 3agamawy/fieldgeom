---
source_file: "include/fieldgeom/brep/curvature.h"
type: "code"
community: "Community 56"
location: "L41"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_56
---

# FaceSurface

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::FaceSurface` · in [[brepcurvature.h]] · [include/fieldgeom/brep/curvature.h:41](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/curvature.h:41)

```cpp
// The surface that a face of a solid lies on. `face` is an index into Model::faces.
struct FaceSurface {
  bool found = false;
  SurfaceGeom g;                          // when `free` is null
  std::shared_ptr<const PatchFace> free;  // a freeform face
  const char* why = "";
};
```
<!-- context:end -->

## Connections
- [[FaceGeometry]] - `references` [EXTRACTED]
- [[PatchFace]] - `references` [EXTRACTED]
- [[SurfaceGeom]] - `references` [EXTRACTED]
- [[brepcurvature.h]] - `contains` [EXTRACTED]
- [[curvature()_1]] - `references` [EXTRACTED]
- [[curved()]] - `references` [EXTRACTED]
- [[foot_on()_1]] - `references` [EXTRACTED]
- [[found_11]] - `defines` [EXTRACTED]
- [[free_1]] - `defines` [EXTRACTED]
- [[g_7]] - `defines` [EXTRACTED]
- [[no_surface()]] - `references` [EXTRACTED]
- [[plane()_1]] - `references` [EXTRACTED]
- [[shared_ptr_49]] - `references` [EXTRACTED]
- [[surface_of()]] - `references` [EXTRACTED]
- [[surface_of()_1]] - `references` [EXTRACTED]
- [[why_10]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_56