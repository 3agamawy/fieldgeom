---
source_file: "src/brep/face_set_data.h"
type: "code"
community: "Community 122"
location: "L156"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_122
---

# nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_data.h]] · [src/brep/face_set_data.h:156](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_data.h:156)

```cpp
  std::vector<std::uint32_t> exact;     // the faces that are evaluated
  std::vector<std::uint32_t> boxes;     // the faces that are not, with a box
  std::vector<Node> nodes;              // the hierarchy over `exact`. nodes[0] is the root
```
<!-- context:end -->

## Connections
- [[FaceSetData]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_122