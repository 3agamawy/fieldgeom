---
source_file: "src/graph/graph.cpp"
type: "code"
community: "Community 101"
location: "L286"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_101
---

# Graph::active_inputs()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::Graph::active_inputs` · in [[graph.cpp]] · [src/graph/graph.cpp:286](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/graph.cpp:286)

```cpp
std::vector<NodeId> Graph::active_inputs(const Node& node) const {
  std::vector<NodeId> out;
  for (const NodeId id : node.inputs) {
    const Node* n = find(id);
    if (n == nullptr || !n->suppressed) {
      out.push_back(id);
    }
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[dot-find()_1]] - `calls` [EXTRACTED]
- [[Graph]] - `method` [EXTRACTED]
- [[Node]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[graph.cpp]] - `contains` [EXTRACTED]
- [[vector_1]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_101