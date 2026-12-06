---
source_file: "src/brep/face_set_data.h"
type: "code"
community: "B-spline Forms"
location: "L99"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/B-spline_Forms
---

# of_model

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_data.h]] · [src/brep/face_set_data.h:99](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_data.h:99)

```cpp
  std::vector<PFace> faces;             // in the order of the solid's shells
  std::vector<std::uint32_t> of_model;  // Model::faces index -> faces index, or kNoIndex
```
<!-- context:end -->

## Connections
- [[FaceSetData]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/B-spline_Forms