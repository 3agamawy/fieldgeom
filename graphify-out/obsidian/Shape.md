---
source_file: "include/fieldgeom/graph/shape.h"
type: "code"
community: "Community 79"
location: "L41"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_79
---

# Shape

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::Shape` · in [[shape.h]] · [include/fieldgeom/graph/shape.h:41](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/graph/shape.h:41)

```cpp
struct Shape {
  Graph graph;
  NodeId root;
  friend bool operator==(const Shape&, const Shape&) = default;
};
```
<!-- context:end -->

## Connections
- [[Graph]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[graph_2]] - `defines` [EXTRACTED]
- [[root_4]] - `defines` [EXTRACTED]
- [[shape.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_79