---
source_file: "src/graph/graph.cpp"
type: "code"
community: "Community 149"
location: "L255"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_149
---

# Graph::restore()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::Graph::restore` · in [[graph.cpp]] · [src/graph/graph.cpp:255](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/graph.cpp:255)

```cpp
bool Graph::restore(std::vector<Node> nodes, std::vector<Param> params, std::uint64_t next_node,
                    std::uint64_t next_param, Graph& out) {
  std::uint64_t last = 0;
  for (const Node& n : nodes) {
    if (n.id.v <= last) {
      return false;
    }
    last = n.id.v;
  }
  if (next_node <= last) {
    return false;
  }
  last = 0;
  for (const Param& p : params) {
    if (p.id.v <= last) {
      return false;
    }
    last = p.id.v;
  }
  if (next_param <= last) {
    return false;
  }
  Graph g;
  g.nodes_ = std::move(nodes);
  g.params_ = std::move(params);
  g.next_node_ = next_node;
  g.next_param_ = next_param;
  out = std::move(g);
  return true;
}
```
<!-- context:end -->

## Connections
- [[dot-read()_2]] - `calls` [EXTRACTED]
- [[Graph]] - `method` [EXTRACTED]
- [[H6 ids are never given out twice, across a save and a load (next_ids)]] - `rationale_for` [INFERRED]
- [[Node_4]] - `references` [EXTRACTED]
- [[Param_2]] - `references` [EXTRACTED]
- [[graph.cpp]] - `contains` [EXTRACTED]
- [[uint64_t_75]] - `references` [EXTRACTED]
- [[vector_31]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_149