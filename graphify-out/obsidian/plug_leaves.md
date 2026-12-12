---
source_file: "include/fieldgeom/feature/edit.h"
type: "code"
community: "Community 278"
location: "L67"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_278
---

# plug_leaves

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[edit.h]] · [include/fieldgeom/feature/edit.h:67](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/feature/edit.h:67)

```cpp
  std::vector<graph::NodeId> plugs;         // placed nodes that take the imported feature away
  std::vector<graph::NodeId> makers;        // placed nodes that make it again
  std::vector<graph::NodeId> plug_leaves;   // the primitives under `plugs`, in their order
```
<!-- context:end -->

## Connections
- [[EditedRound]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_278