---
source_file: "src/brep/face_set_data.h"
type: "code"
community: "Community 91"
location: "L67"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_91
---

# Node

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::Node` · in [[face_set_data.h]] · [src/brep/face_set_data.h:67](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_data.h:67)

```cpp
// A node of a hierarchy of boxes: over the faces of the solid, or over the edges of one face.
struct Node {
  Box3 box;
  std::uint32_t child[2] = {kNoIndex, kNoIndex};  // kNoIndex: a leaf
  std::uint32_t first = 0;                        // leaf: its items are order[first .. first+count)
  std::uint32_t count = 0;
};
```
<!-- context:end -->

## Connections
- [[Box3]] - `references` [EXTRACTED]
- [[FaceSetData]] - `references` [EXTRACTED]
- [[PFace]] - `references` [EXTRACTED]
- [[box_23]] - `defines` [EXTRACTED]
- [[child_9]] - `defines` [EXTRACTED]
- [[count_20]] - `defines` [EXTRACTED]
- [[face_set_data.h]] - `contains` [EXTRACTED]
- [[first_15]] - `defines` [EXTRACTED]
- [[uint32_t_110]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_91