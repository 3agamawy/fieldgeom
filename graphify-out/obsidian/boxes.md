---
source_file: "src/brep/face_set_data.h"
type: "code"
community: "Diagnostics Test Helpers"
location: "L101"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Test_Helpers
---

# boxes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_data.h]] · [src/brep/face_set_data.h:101](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_data.h:101)

```cpp
  std::vector<std::uint32_t> of_model;  // Model::faces index -> faces index, or kNoIndex
  std::vector<std::uint32_t> exact;     // the faces that are evaluated
  std::vector<std::uint32_t> boxes;     // the faces that are not, with a box
```
<!-- context:end -->

## Connections
- [[FaceSetData]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostics_Test_Helpers