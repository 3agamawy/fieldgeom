---
source_file: "src/brep/face_set_data.h"
type: "code"
community: "B-spline Forms"
location: "L100"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/B-spline_Forms
---

# exact

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_data.h]] · [src/brep/face_set_data.h:100](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_data.h:100)

```cpp
  std::vector<PFace> faces;             // in the order of the solid's shells
  std::vector<std::uint32_t> of_model;  // Model::faces index -> faces index, or kNoIndex
  std::vector<std::uint32_t> exact;     // the faces that are evaluated
```
<!-- context:end -->

## Connections
- [[FaceSetData]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/B-spline_Forms