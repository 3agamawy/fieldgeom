---
source_file: "include/fieldgeom/graph/graph.h"
type: "code"
community: "Community 71"
location: "L87"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_71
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
- [[dot-error()]] - `references` [EXTRACTED]
- [[dot-input()]] - `references` [EXTRACTED]
- [[dot-nodes()]] - `references` [EXTRACTED]
- [[dot-primitive()]] - `references` [EXTRACTED]
- [[dot-rule()]] - `references` [EXTRACTED]
- [[dot-sizes()]] - `references` [EXTRACTED]
- [[dot-transform_of()]] - `references` [EXTRACTED]
- [[Graph]] - `references` [EXTRACTED]
- [[Graphactive_inputs()]] - `references` [EXTRACTED]
- [[Graphfind()]] - `references` [EXTRACTED]
- [[Graphwith_node()]] - `references` [EXTRACTED]
- [[Kind]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[ResourceId]] - `references` [EXTRACTED]
- [[Scalar]] - `references` [EXTRACTED]
- [[args_1]] - `defines` [EXTRACTED]
- [[check_node()]] - `references` [EXTRACTED]
- [[describe()_1]] - `references` [EXTRACTED]
- [[describe()]] - `references` [EXTRACTED]
- [[error()]] - `references` [EXTRACTED]
- [[frame_of()]] - `references` [EXTRACTED]
- [[graph.h]] - `contains` [EXTRACTED]
- [[id_5]] - `defines` [EXTRACTED]
- [[inputs]] - `defines` [EXTRACTED]
- [[kernel_sizes()]] - `references` [EXTRACTED]
- [[kind_6]] - `defines` [EXTRACTED]
- [[name_18]] - `defines` [EXTRACTED]
- [[resources_1]] - `defines` [EXTRACTED]
- [[string_27]] - `references` [EXTRACTED]
- [[suppressed]] - `defines` [EXTRACTED]
- [[vector_27]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_71