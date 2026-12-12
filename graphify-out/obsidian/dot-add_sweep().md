---
source_file: "include/fieldgeom/graph/graph.h"
type: "code"
community: "Community 35"
location: "L120"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_35
---

# .add_sweep()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::Graph::add_sweep` · in [[graph.h]] · [include/fieldgeom/graph/graph.h:120](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/graph/graph.h:120)

```cpp
  // The solid that a tool sweeps along its moves (fieldgeom/sweep/sweep.h), named by its hash.
  NodeId add_sweep(const ResourceId& swept, std::string_view name = {});
```
<!-- context:end -->

## Connections
- [[Graph]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_35