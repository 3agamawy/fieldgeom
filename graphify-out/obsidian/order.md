---
source_file: "src/brep/face_set_data.h"
type: "code"
community: "Assembly Reader"
location: "L111"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Assembly_Reader
---

# order

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_data.h]] · [src/brep/face_set_data.h:111](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_data.h:111)

```cpp
  std::vector<std::uint32_t> boxes;     // the faces that are not, with a box
  std::vector<Node> nodes;              // the hierarchy over `exact`. nodes[0] is the root
  std::vector<std::uint32_t> order;
```
<!-- context:end -->

## Connections
- [[FaceSetData]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Assembly_Reader