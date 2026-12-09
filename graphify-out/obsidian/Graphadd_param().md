---
source_file: "src/graph/graph.cpp"
type: "code"
community: "Community 219"
location: "L241"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_219
---

# Graph::add_param()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::Graph::add_param` · in [[graph.cpp]] · [src/graph/graph.cpp:241](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/graph.cpp:241)

```cpp
ParamId Graph::add_param(std::string_view name, double value) {
  params_.push_back({ParamId{next_param_++}, std::string(name), value});
  return params_.back().id;
}
```
<!-- context:end -->

## Connections
- [[Graph]] - `method` [EXTRACTED]
- [[ParamId]] - `references` [EXTRACTED]
- [[graph.cpp]] - `contains` [EXTRACTED]
- [[string_view_13]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_219