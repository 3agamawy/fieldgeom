---
source_file: "include/fieldgeom/api/scene.h"
type: "code"
community: "Community 232"
location: "L43"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_232
---

# SceneSolid

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::SceneSolid` · in [[scene.h]] · [include/fieldgeom/api/scene.h:43](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/scene.h:43)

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
- [[set_4]] - `defines` [EXTRACTED]
- [[shared_ptr_19]] - `references` [EXTRACTED]
- [[solid_7]] - `defines` [EXTRACTED]
- [[uint32_t_42]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_232