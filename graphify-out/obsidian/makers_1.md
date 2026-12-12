---
source_file: "include/fieldgeom/feature/edit.h"
type: "code"
community: "Community 278"
location: "L66"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_278
---

# makers

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[edit.h]] · [include/fieldgeom/feature/edit.h:66](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/feature/edit.h:66)

```cpp
  double over = 0.0;                        // how far a plug reaches into the material, mm
  std::vector<graph::NodeId> plugs;         // placed nodes that take the imported feature away
  std::vector<graph::NodeId> makers;        // placed nodes that make it again
```
<!-- context:end -->

## Connections
- [[EditedRound]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_278