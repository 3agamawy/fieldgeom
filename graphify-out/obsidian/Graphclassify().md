---
source_file: "src/graph/graph.cpp"
type: "code"
community: "Community 178"
location: "L337"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_178
---

# Graph::classify()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::Graph::classify` · in [[graph.cpp]] · [src/graph/graph.cpp:337](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/graph.cpp:337)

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

#graphify/code #graphify/EXTRACTED #community/Community_178