---
source_file: "src/brep/face_set_data.h"
type: "code"
community: "Diagnostics Test Helpers"
location: "L55"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Test_Helpers
---

# uses

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_data.h]] · [src/brep/face_set_data.h:55](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_data.h:55)

```cpp
  std::uint32_t v1 = kNoIndex;                   // and where it ends
  std::uint32_t face[2] = {kNoIndex, kNoIndex};  // the faces that use it
  std::uint8_t uses = 0;
```
<!-- context:end -->

## Connections
- [[PEdge]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostics_Test_Helpers