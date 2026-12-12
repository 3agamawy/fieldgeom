---
source_file: "include/fieldgeom/api/scene.h"
type: "code"
community: "Community 232"
location: "L46"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_232
---

# node

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[scene.h]] · [include/fieldgeom/api/scene.h:46](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/scene.h:46)

```cpp
  std::uint32_t part = 0;   // index into ImportResult::parts
  std::uint32_t solid = 0;  // index into the part's Model::solids
  graph::NodeId node;       // its FaceSet node
```
<!-- context:end -->

## Connections
- [[SceneSolid]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_232