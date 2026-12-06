---
source_file: "include/fieldgeom/graph/graph.h"
type: "code"
community: "Byte Sources"
location: "L138"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Byte_Sources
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
- [[edited()_1]] - `calls` [INFERRED]
- [[span_11]] - `references` [EXTRACTED]
- [[to_json()_1]] - `calls` [INFERRED]
- [[write_json()_1]] - `calls` [INFERRED]
- [[write_text()_1]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Byte_Sources