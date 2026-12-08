---
source_file: "include/fieldgeom/api/scene.h"
type: "code"
community: "Community 248"
location: "L35"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_248
---

# SceneSolid

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::SceneSolid` · in [[scene.h]] · [include/fieldgeom/api/scene.h:35](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/scene.h:35)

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
- [[FaceSet_10]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[Scene]] - `references` [EXTRACTED]
- [[node_10]] - `defines` [EXTRACTED]
- [[part_7]] - `defines` [EXTRACTED]
- [[scene.h]] - `contains` [EXTRACTED]
- [[set_3]] - `defines` [EXTRACTED]
- [[shared_ptr_24]] - `references` [EXTRACTED]
- [[solid_8]] - `defines` [EXTRACTED]
- [[uint32_t_34]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_248