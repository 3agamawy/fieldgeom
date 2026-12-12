---
source_file: "include/fieldgeom/compile/program.h"
type: "code"
community: "Community 143"
location: "L63"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_143
---

# Leaf

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::compile::Leaf` · in [[program.h]] · [include/fieldgeom/compile/program.h:63](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/compile/program.h:63)

```cpp
struct Leaf {
  LeafKind kind = LeafKind::Sphere;
  Placement place;
  prim::Params params{};       // primitives: the sizes, in the leaf's own frame
  std::uint32_t resource = 0;  // FaceSet: index into Program::face_sets
  graph::NodeId source;        // the node this leaf came from, for identity
  std::uint32_t instance = 0;  // index into Program::instances
  Box3 bounds;                 // a world box that contains the leaf's surface
  // A solid that was worked out from a design (fieldgeom/boundary): where each face comes from.
  std::shared_ptr<const std::vector<FaceFrom>> from;
};
```
<!-- context:end -->

## Connections
- [[Box3]] - `references` [EXTRACTED]
- [[FaceFrom]] - `references` [EXTRACTED]
- [[LeafKind]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[Params_3]] - `references` [EXTRACTED]
- [[Placement]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[bounds_1]] - `defines` [EXTRACTED]
- [[from_2]] - `defines` [EXTRACTED]
- [[instance_3]] - `defines` [EXTRACTED]
- [[kind_7]] - `defines` [EXTRACTED]
- [[named()]] - `references` [EXTRACTED]
- [[params]] - `defines` [EXTRACTED]
- [[patch_of()]] - `references` [EXTRACTED]
- [[place_6]] - `defines` [EXTRACTED]
- [[program.h]] - `contains` [EXTRACTED]
- [[resource]] - `defines` [EXTRACTED]
- [[shared_ptr_45]] - `references` [EXTRACTED]
- [[source_3]] - `defines` [EXTRACTED]
- [[uint32_t_18]] - `references` [EXTRACTED]
- [[vector_130]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_143