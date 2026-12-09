---
source_file: "src/graph/graph.cpp"
type: "code"
community: "Community 219"
location: "L306"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_219
---

# Graph::find()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::Graph::find` · in [[graph.cpp]] · [src/graph/graph.cpp:306](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/graph.cpp:306)

```cpp
const Node* Graph::find(NodeId id) const {
  const auto it = std::lower_bound(nodes_.begin(), nodes_.end(), id,
                                   [](const Node& n, NodeId want) { return n.id < want; });
  return (it != nodes_.end() && it->id == id) ? &*it : nullptr;
}
```
<!-- context:end -->

## Connections
- [[Graph]] - `method` [EXTRACTED]
- [[Node_10]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[graph.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_219