---
source_file: "include/fieldgeom/api/scene.h"
type: "code"
community: "Community 132"
location: "L38"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_132
---

# set

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[scene.h]] · [include/fieldgeom/api/scene.h:38](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/scene.h:38)

```cpp
  std::uint32_t solid = 0;  // index into the part's Model::solids
  graph::NodeId node;       // its FaceSet node
  std::shared_ptr<const brep::FaceSet> set;
```
<!-- context:end -->

## Connections
- [[SceneSolid]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_132