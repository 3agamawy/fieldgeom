---
source_file: "include/fieldgeom/api/scene.h"
type: "code"
community: "Community 19"
location: "L50"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_19
---

# components

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[scene.h]] · [include/fieldgeom/api/scene.h:50](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/scene.h:50)

```cpp
  graph::NodeId root;                     // v == 0: the import holds no solid
  std::vector<graph::NodeId> components;  // per component of the assembly. v == 0: holds no solid
```
<!-- context:end -->

## Connections
- [[Scene]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_19