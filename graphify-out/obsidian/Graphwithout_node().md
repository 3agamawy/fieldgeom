---
source_file: "src/graph/graph.cpp"
type: "code"
community: "Diagnostic Severity"
location: "L297"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostic_Severity
---

# Graph::without_node()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::Graph::without_node` · in [[graph.cpp]] · [src/graph/graph.cpp:297](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/graph.cpp:297)

```cpp
Graph Graph::without_node(NodeId id) const {
  Graph out = *this;
  std::erase_if(out.nodes_, [&](const Node& n) { return n.id == id; });
  for (Node& n : out.nodes_) {
    std::erase(n.inputs, id);
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[Graph]] - `method` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[graph.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostic_Severity