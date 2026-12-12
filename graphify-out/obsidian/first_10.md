---
source_file: "include/fieldgeom/feature/edit.h"
type: "code"
community: "Community 278"
location: "L70"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_278
---

# first

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[edit.h]] · [include/fieldgeom/feature/edit.h:70](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/feature/edit.h:70)

```cpp
  std::vector<graph::NodeId> maker_leaves;  // the primitives under `makers`, in their order
  graph::NodeId below;  // what stood for the solid before this feature was edited
  graph::NodeId first;  // the two nodes that wrap it: `first` takes `below`, `last` takes `first`
```
<!-- context:end -->

## Connections
- [[EditedRound]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_278