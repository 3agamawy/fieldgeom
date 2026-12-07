---
source_file: "src/brep/face_set_data.h"
type: "code"
community: "Assembly Reader"
location: "L94"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Assembly_Reader
---

# Node

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::Node` · in [[face_set_data.h]] · [src/brep/face_set_data.h:94](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_data.h:94)

```cpp
struct Node {
  Box3 box;
  std::uint32_t child[2] = {kNoIndex, kNoIndex};  // kNoIndex: a leaf
  std::uint32_t first = 0;                        // leaf: its faces are order[first .. first+count)
  std::uint32_t count = 0;
};
```
<!-- context:end -->

## Connections
- [[Box3]] - `references` [EXTRACTED]
- [[FaceSetData]] - `references` [EXTRACTED]
- [[box_6]] - `defines` [EXTRACTED]
- [[child]] - `defines` [EXTRACTED]
- [[count_1]] - `defines` [EXTRACTED]
- [[face_set_data.h]] - `contains` [EXTRACTED]
- [[first_1]] - `defines` [EXTRACTED]
- [[uint32_t_20]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Assembly_Reader