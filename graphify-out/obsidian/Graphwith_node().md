---
source_file: "src/graph/graph.cpp"
type: "code"
community: "Community 219"
location: "L287"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_219
---

# Graph::with_node()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::Graph::with_node` · in [[graph.cpp]] · [src/graph/graph.cpp:287](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/graph.cpp:287)

```cpp
Graph Graph::with_node(const Node& node) const {
  Graph out = *this;
  for (Node& n : out.nodes_) {
    if (n.id == node.id) {
      n = node;
    }
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[Graph]] - `method` [EXTRACTED]
- [[Node_10]] - `references` [EXTRACTED]
- [[graph.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_219