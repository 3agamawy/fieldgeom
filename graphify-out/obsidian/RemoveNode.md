---
source_file: "include/fieldgeom/graph/history.h"
type: "code"
community: "Surface and Curve Kinds"
location: "L41"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Surface_and_Curve_Kinds
---

# RemoveNode

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::RemoveNode` · in [[history.h]] · [include/fieldgeom/graph/history.h:41](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/graph/history.h:41)

```cpp
// "graph.remove_node": the node goes, and so does every mention of it as an input. Refused when
// that would leave another node with fewer inputs than its kind takes.
struct RemoveNode {
  NodeId node;
};
```
<!-- context:end -->

## Connections
- [[dot-operator()()_1]] - `references` [EXTRACTED]
- [[dot-operator()()]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[history.h]] - `contains` [EXTRACTED]
- [[node_14]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Surface_and_Curve_Kinds