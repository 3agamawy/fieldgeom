---
source_file: "include/fieldgeom/graph/graph.h"
type: "code"
community: "Community 219"
location: "L110"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_219
---

# .add()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::Graph::add` · in [[graph.h]] · [include/fieldgeom/graph/graph.h:110](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/graph/graph.h:110)

```cpp
  // Adds a node and returns its new id. Nothing is checked here: see validate.
  NodeId add(Kind kind, std::span<const NodeId> inputs, std::span<const Scalar> args,
             std::string_view name = {});
```
<!-- context:end -->

## Connections
- [[Graph]] - `method` [EXTRACTED]
- [[Graphadd()]] - `calls` [EXTRACTED]
- [[Graphadd_face_set()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_219