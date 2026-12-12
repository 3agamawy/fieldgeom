---
source_file: "include/fieldgeom/feature/edit.h"
type: "code"
community: "Community 141"
location: "L68"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_141
---

# maker_leaves

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[edit.h]] · [include/fieldgeom/feature/edit.h:68](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/feature/edit.h:68)

```cpp
  std::vector<graph::NodeId> makers;        // placed nodes that make it again
  std::vector<graph::NodeId> plug_leaves;   // the primitives under `plugs`, in their order
  std::vector<graph::NodeId> maker_leaves;  // the primitives under `makers`, in their order
```
<!-- context:end -->

## Connections
- [[EditedRound]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_141