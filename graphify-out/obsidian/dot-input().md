---
source_file: "src/graph/graph.cpp"
type: "code"
community: "Surface and Curve Kinds"
location: "L174"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Surface_and_Curve_Kinds
---

# .input()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[graph.cpp]] · [src/graph/graph.cpp:174](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/graph.cpp:174)

```cpp
  DistanceClass input(const Node& n, std::size_t i) {
    const Node* child = g_.find(n.inputs[i]);
    return (child == nullptr || child->suppressed) ? no_promise() : of(n.inputs[i]);
  }
```
<!-- context:end -->

## Connections
- [[dot-of()]] - `calls` [EXTRACTED]
- [[dot-rule()]] - `calls` [EXTRACTED]
- [[Classifier]] - `method` [EXTRACTED]
- [[DistanceClass]] - `references` [EXTRACTED]
- [[Node_6]] - `references` [EXTRACTED]
- [[no_promise()]] - `calls` [EXTRACTED]
- [[size_t_6]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Surface_and_Curve_Kinds