---
source_file: "src/graph/graph.cpp"
type: "code"
community: "Community 149"
location: "L339"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_149
---

# Graph::check_nodes()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::Graph::check_nodes` · in [[graph.cpp]] · [src/graph/graph.cpp:339](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/graph.cpp:339)

```cpp
std::vector<Diagnostic> Graph::check_nodes() const {
  std::vector<Diagnostic> out;
  for (const Node& n : nodes_) {
    for (Diagnostic& d : check_node(*this, n)) {
      out.push_back(std::move(d));
    }
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[Diagnostic]] - `references` [EXTRACTED]
- [[Graph]] - `method` [EXTRACTED]
- [[check_node()]] - `calls` [EXTRACTED]
- [[graph.cpp]] - `contains` [EXTRACTED]
- [[vector_26]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_149