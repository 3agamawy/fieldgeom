---
source_file: "src/graph/graph.cpp"
type: "code"
community: "Community 149"
location: "L315"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_149
---

# Graph::find()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::Graph::find` · in [[graph.cpp]] · [src/graph/graph.cpp:315](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/graph.cpp:315)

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
- [[Node_4]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[graph.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_149