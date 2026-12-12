---
source_file: "src/graph/graph.cpp"
type: "code"
community: "Community 149"
location: "L335"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_149
---

# Graph::active_inputs()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::Graph::active_inputs` · in [[graph.cpp]] · [src/graph/graph.cpp:335](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/graph.cpp:335)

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
- [[dot-find()_2]] - `calls` [EXTRACTED]
- [[Graph]] - `method` [EXTRACTED]
- [[Node_4]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[graph.cpp]] - `contains` [EXTRACTED]
- [[vector_31]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_149