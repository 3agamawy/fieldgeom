---
source_file: "include/fieldgeom/graph/graph.h"
type: "code"
community: "Community 53"
location: "L138"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_53
---

# .params()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::Graph::params` · in [[graph.h]] · [include/fieldgeom/graph/graph.h:138](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/graph/graph.h:138)

```cpp
  std::span<const Node> nodes() const { return nodes_; }     // in id order
  std::span<const Param> params() const { return params_; }  // in id order
```
<!-- context:end -->

## Connections
- [[Graph]] - `method` [EXTRACTED]
- [[Param]] - `references` [EXTRACTED]
- [[changed()]] - `calls` [INFERRED]
- [[check()_4]] - `calls` [INFERRED]
- [[edited()]] - `calls` [INFERRED]
- [[span_28]] - `references` [EXTRACTED]
- [[to_json()_1]] - `calls` [INFERRED]
- [[write_json()_3]] - `calls` [INFERRED]
- [[write_text()_2]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_53