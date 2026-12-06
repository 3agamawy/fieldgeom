---
source_file: "src/graph/graph.cpp"
type: "code"
community: "Surface and Curve Kinds"
location: "L114"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Surface_and_Curve_Kinds
---

# .of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[graph.cpp]] · [src/graph/graph.cpp:114](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/graph.cpp:114)

```cpp
  DistanceClass of(NodeId id) {
    if (const auto it = memo_.find(id.v); it != memo_.end()) {
      return it->second;
    }
    memo_[id.v] = no_promise();  // what a node sees if it is its own input
    const Node* n = g_.find(id);
    const DistanceClass c = (n == nullptr || !check_node(g_, *n).empty()) ? no_promise() : rule(*n);
    memo_[id.v] = c;
    return c;
  }
```
<!-- context:end -->

## Connections
- [[dot-input()]] - `calls` [EXTRACTED]
- [[dot-rule()]] - `calls` [EXTRACTED]
- [[Classifier]] - `method` [EXTRACTED]
- [[DistanceClass]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[check_node()]] - `calls` [EXTRACTED]
- [[no_promise()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Surface_and_Curve_Kinds