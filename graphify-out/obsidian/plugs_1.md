---
source_file: "include/fieldgeom/feature/edit.h"
type: "code"
community: "Community 278"
location: "L65"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_278
---

# plugs

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[edit.h]] · [include/fieldgeom/feature/edit.h:65](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/feature/edit.h:65)

```cpp
  Vec3 shift;                               // now, from where it was imported
  double over = 0.0;                        // how far a plug reaches into the material, mm
  std::vector<graph::NodeId> plugs;         // placed nodes that take the imported feature away
```
<!-- context:end -->

## Connections
- [[EditedRound]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_278