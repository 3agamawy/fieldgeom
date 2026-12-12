---
source_file: "include/fieldgeom/feature/edit.h"
type: "code"
community: "Community 278"
location: "L69"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_278
---

# below

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[edit.h]] · [include/fieldgeom/feature/edit.h:69](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/feature/edit.h:69)

```cpp
  std::vector<graph::NodeId> plug_leaves;   // the primitives under `plugs`, in their order
  std::vector<graph::NodeId> maker_leaves;  // the primitives under `makers`, in their order
  graph::NodeId below;  // what stood for the solid before this feature was edited
```
<!-- context:end -->

## Connections
- [[EditedRound]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_278