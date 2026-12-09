---
source_file: "include/fieldgeom/api/simulate.h"
type: "code"
community: "Community 296"
location: "L28"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_296
---

# PlacedScene

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::PlacedScene` · in [[apisimulate.h]] · [include/fieldgeom/api/simulate.h:28](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/simulate.h:28)

```cpp
struct PlacedScene {
  std::shared_ptr<const Scene> scene;
  Frame3 at;  // its own frame in the world
};
```
<!-- context:end -->

## Connections
- [[Frame3]] - `references` [EXTRACTED]
- [[Scene_17]] - `references` [EXTRACTED]
- [[Simulation]] - `references` [EXTRACTED]
- [[apisimulate.h]] - `contains` [EXTRACTED]
- [[at_23]] - `defines` [EXTRACTED]
- [[scene_18]] - `defines` [EXTRACTED]
- [[shared_ptr_25]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_296