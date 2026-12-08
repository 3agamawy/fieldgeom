---
source_file: "include/fieldgeom/compile/program.h"
type: "code"
community: "Community 99"
location: "L54"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_99
---

# Leaf

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::compile::Leaf` · in [[program.h]] · [include/fieldgeom/compile/program.h:54](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/compile/program.h:54)

```cpp
struct Leaf {
  LeafKind kind = LeafKind::Sphere;
  Placement place;
  prim::Params params{};       // primitives: the sizes, in the leaf's own frame
  std::uint32_t resource = 0;  // FaceSet: index into Program::face_sets
  graph::NodeId source;        // the node this leaf came from, for identity
  std::uint32_t instance = 0;  // index into Program::instances
  Box3 bounds;                 // a world box that contains the leaf's surface
};
```
<!-- context:end -->

## Connections
- [[Box3]] - `references` [EXTRACTED]
- [[LeafKind]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[Params_1]] - `references` [EXTRACTED]
- [[Placement]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[bounds_2]] - `defines` [EXTRACTED]
- [[instance_2]] - `defines` [EXTRACTED]
- [[kind_24]] - `defines` [EXTRACTED]
- [[params_4]] - `defines` [EXTRACTED]
- [[place_10]] - `defines` [EXTRACTED]
- [[program.h]] - `contains` [EXTRACTED]
- [[resource]] - `defines` [EXTRACTED]
- [[source_12]] - `defines` [EXTRACTED]
- [[uint32_t_49]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_99