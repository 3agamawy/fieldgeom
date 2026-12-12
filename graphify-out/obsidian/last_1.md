---
source_file: "include/fieldgeom/feature/edit.h"
type: "code"
community: "Community 278"
location: "L71"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_278
---

# last

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[edit.h]] · [include/fieldgeom/feature/edit.h:71](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/feature/edit.h:71)

```cpp
  graph::NodeId below;  // what stood for the solid before this feature was edited
  graph::NodeId first;  // the two nodes that wrap it: `first` takes `below`, `last` takes `first`
  graph::NodeId last;
```
<!-- context:end -->

## Connections
- [[EditedRound]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_278