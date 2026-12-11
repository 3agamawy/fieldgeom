---
source_file: "src/brep/face_set_data.h"
type: "code"
community: "Community 136"
location: "L61"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_136
---

# uses

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_data.h]] · [src/brep/face_set_data.h:61](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_data.h:61)

```cpp
  std::uint32_t v1 = kNoIndex;                   // and where it ends
  std::uint32_t face[2] = {kNoIndex, kNoIndex};  // the faces that use it
  std::uint8_t uses = 0;  // more than 2: the surface touches itself along the edge. 255: or more
```
<!-- context:end -->

## Connections
- [[PEdge]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_136