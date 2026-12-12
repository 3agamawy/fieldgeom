---
source_file: "src/graph/graph.cpp"
type: "code"
community: "Community 35"
location: "L346"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_35
---

# Graph::classify()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::Graph::classify` · in [[graph.cpp]] · [src/graph/graph.cpp:346](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/graph.cpp:346)

```cpp
DistanceClass Graph::classify(NodeId id) const { return Classifier(*this).of(id); }
```
<!-- context:end -->

## Connections
- [[dot-Classifier()]] - `calls` [EXTRACTED]
- [[DistanceClass]] - `references` [EXTRACTED]
- [[Graph]] - `method` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[graph.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_35