---
source_file: "include/fieldgeom/graph/graph.h"
type: "code"
community: "Community 71"
location: "L136"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_71
---

# .params()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::Graph::params` · in [[graph.h]] · [include/fieldgeom/graph/graph.h:136](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/graph/graph.h:136)

```cpp
  std::span<const Node> nodes() const { return nodes_; }     // in id order
  std::span<const Param> params() const { return params_; }  // in id order
```
<!-- context:end -->

## Connections
- [[Graph]] - `method` [EXTRACTED]
- [[Param]] - `references` [EXTRACTED]
- [[span_9]] - `references` [EXTRACTED]
- [[to_json()_1]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_71