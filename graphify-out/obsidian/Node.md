---
source_file: "include/fieldgeom/graph/graph.h"
type: "code"
community: "Community 365"
location: "L87"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_365
---

# Node

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::Node` · in [[graph.h]] · [include/fieldgeom/graph/graph.h:87](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/graph/graph.h:87)

```cpp
struct Node {
  NodeId id;
  Kind kind = Kind::Union;
  std::string name;  // optional, for people
  std::vector<NodeId> inputs;
  std::vector<Scalar> args;
  std::vector<ResourceId> resources;
  // A suppressed node is treated as absent: a Boolean leaves it out. Nothing else can do without
  // its input, so there it is an error (see validate).
  bool suppressed = false;
  friend bool operator==(const Node&, const Node&) = default;
};
```
<!-- context:end -->

## Connections
- [[dot-nodes()]] - `references` [EXTRACTED]
- [[Graph]] - `references` [EXTRACTED]
- [[Kind_3]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[ResourceId]] - `references` [EXTRACTED]
- [[Scalar]] - `references` [EXTRACTED]
- [[args_1]] - `defines` [EXTRACTED]
- [[graph.h]] - `contains` [EXTRACTED]
- [[id_14]] - `defines` [EXTRACTED]
- [[inputs]] - `defines` [EXTRACTED]
- [[kind_24]] - `defines` [EXTRACTED]
- [[name_33]] - `defines` [EXTRACTED]
- [[resources_1]] - `defines` [EXTRACTED]
- [[string_73]] - `references` [EXTRACTED]
- [[suppressed]] - `defines` [EXTRACTED]
- [[vector_89]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_365