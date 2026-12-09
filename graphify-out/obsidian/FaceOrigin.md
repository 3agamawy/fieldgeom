---
source_file: "include/fieldgeom/graph/feature.h"
type: "code"
community: "Community 45"
location: "L38"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_45
---

# FaceOrigin

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::FaceOrigin` · in [[feature.h]] · [include/fieldgeom/graph/feature.h:38](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/graph/feature.h:38)

```cpp
// One surface of the shape: a face of a leaf node. For a primitive the face is its number in
// fieldgeom/prim/primitive.h (a cylinder: 0 side, 1 bottom, 2 top). For an imported solid it is
// the index of the face in the part's model. This is what an evaluation reports as PatchId.
struct FaceOrigin {
  NodeId node;
  std::uint32_t face = 0;
  friend constexpr auto operator<=>(const FaceOrigin&, const FaceOrigin&) = default;
};
```
<!-- context:end -->

## Connections
- [[Face_2]] - `references` [EXTRACTED]
- [[FaceName]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[Resolved]] - `references` [EXTRACTED]
- [[face_34]] - `defines` [EXTRACTED]
- [[face_text()_1]] - `references` [EXTRACTED]
- [[feature.h]] - `contains` [EXTRACTED]
- [[node_17]] - `defines` [EXTRACTED]
- [[owner_of()]] - `references` [EXTRACTED]
- [[uint32_t_68]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_45