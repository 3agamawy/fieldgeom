---
source_file: "include/fieldgeom/api/scene.h"
type: "code"
community: "Community 261"
location: "L40"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_261
---

# SceneSolid

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::SceneSolid` · in [[scene.h]] · [include/fieldgeom/api/scene.h:40](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/scene.h:40)

```cpp
// One solid of the import and the node that stands for it.
struct SceneSolid {
  std::uint32_t part = 0;   // index into ImportResult::parts
  std::uint32_t solid = 0;  // index into the part's Model::solids
  graph::NodeId node;       // its FaceSet node
  std::shared_ptr<const brep::FaceSet> set;
};
```
<!-- context:end -->

## Connections
- [[FaceSet_11]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[Scene]] - `references` [EXTRACTED]
- [[node_11]] - `defines` [EXTRACTED]
- [[part_12]] - `defines` [EXTRACTED]
- [[scene.h]] - `contains` [EXTRACTED]
- [[set_5]] - `defines` [EXTRACTED]
- [[shared_ptr_29]] - `references` [EXTRACTED]
- [[solid_10]] - `defines` [EXTRACTED]
- [[uint32_t_44]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_261