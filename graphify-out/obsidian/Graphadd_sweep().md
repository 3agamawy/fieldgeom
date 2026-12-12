---
source_file: "src/graph/graph.cpp"
type: "code"
community: "Community 149"
location: "L238"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_149
---

# Graph::add_sweep()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::Graph::add_sweep` · in [[graph.cpp]] · [src/graph/graph.cpp:238](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/graph.cpp:238)

```cpp
NodeId Graph::add_sweep(const ResourceId& swept, std::string_view name) {
  const NodeId id = add(Kind::Sweep, {}, {}, name);
  nodes_.back().resources.push_back(swept);
  return id;
}
```
<!-- context:end -->

## Connections
- [[dot-add()_3]] - `calls` [EXTRACTED]
- [[Graph]] - `method` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[ResourceId]] - `references` [EXTRACTED]
- [[graph.cpp]] - `contains` [EXTRACTED]
- [[string_view_9]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_149