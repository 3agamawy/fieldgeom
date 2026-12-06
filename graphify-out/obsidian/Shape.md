---
source_file: "include/fieldgeom/graph/shape.h"
type: "code"
community: "Community 148"
location: "L59"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_148
---

# Shape

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::Shape` · in [[shape.h]] · [include/fieldgeom/graph/shape.h:59](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/graph/shape.h:59)

```cpp
struct Shape {
  Graph graph;
  NodeId root;
  Features features;  // what the pieces of the graph are (fieldgeom/graph/feature.h)
  friend bool operator==(const Shape&, const Shape&) = default;
};
```
<!-- context:end -->

## Connections
- [[As built in step 2b the canonical JSON document is the shape file; diff and the store for imported data are not built yet]] - `implements` [INFERRED]
- [[Features_2]] - `references` [EXTRACTED]
- [[Graph]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[Part 2b, fields without STEP a shape file that fg probe and fg view accept; it is the graph's own canonical JSON]] - `implements` [INFERRED]
- [[features_3]] - `defines` [EXTRACTED]
- [[graph_1]] - `defines` [EXTRACTED]
- [[root_1]] - `defines` [EXTRACTED]
- [[shape.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_148