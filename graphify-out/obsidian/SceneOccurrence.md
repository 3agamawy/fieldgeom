---
source_file: "include/fieldgeom/api/scene.h"
type: "code"
community: "Community 261"
location: "L48"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_261
---

# SceneOccurrence

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::SceneOccurrence` · in [[scene.h]] · [include/fieldgeom/api/scene.h:48](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/scene.h:48)

```cpp
// One use of a component inside another and the Transform node that stands for it.
struct SceneOccurrence {
  graph::NodeId node;
  std::uint32_t parent = 0;  // index into Assembly::components: the component that uses
  std::uint32_t child = 0;   // index into that component's children
};
```
<!-- context:end -->

## Connections
- [[NodeId]] - `references` [EXTRACTED]
- [[Scene]] - `references` [EXTRACTED]
- [[child_4]] - `defines` [EXTRACTED]
- [[node_10]] - `defines` [EXTRACTED]
- [[parent_1]] - `defines` [EXTRACTED]
- [[scene.h]] - `contains` [EXTRACTED]
- [[uint32_t_44]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_261