---
source_file: "include/fieldgeom/graph/graph.h"
type: "code"
community: "Community 111"
location: "L48"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_111
---

# NodeId

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::NodeId` · in [[graph.h]] · [include/fieldgeom/graph/graph.h:48](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/graph/graph.h:48)

```cpp
// Ids are given out once, in increasing order, and never reused, so they survive edits.
struct NodeId {
  std::uint64_t v = 0;
  friend constexpr auto operator<=>(const NodeId&, const NodeId&) = default;
};
```
<!-- context:end -->

## Connections
- [[dot-instance_of()]] - `references` [EXTRACTED]
- [[dot-lower()]] - `references` [EXTRACTED]
- [[dot-of()]] - `references` [EXTRACTED]
- [[Block]] - `references` [EXTRACTED]
- [[Context_1]] - `references` [EXTRACTED]
- [[Graphactive_inputs()]] - `references` [EXTRACTED]
- [[Graphadd()]] - `references` [EXTRACTED]
- [[Graphadd_face_set()]] - `references` [EXTRACTED]
- [[Graphclassify()]] - `references` [EXTRACTED]
- [[Graphfind()]] - `references` [EXTRACTED]
- [[Graphvalidate()]] - `references` [EXTRACTED]
- [[InstanceInfo]] - `references` [EXTRACTED]
- [[Leaf]] - `references` [EXTRACTED]
- [[Node]] - `references` [EXTRACTED]
- [[Placed_1]] - `references` [EXTRACTED]
- [[Scene]] - `references` [EXTRACTED]
- [[box()]] - `references` [EXTRACTED]
- [[build()]] - `references` [EXTRACTED]
- [[changes_sign_near()]] - `references` [EXTRACTED]
- [[codes()]] - `references` [EXTRACTED]
- [[collect()]] - `references` [EXTRACTED]
- [[compile()]] - `references` [EXTRACTED]
- [[graph.h]] - `contains` [EXTRACTED]
- [[has_kind()]] - `references` [EXTRACTED]
- [[placed_primitives()]] - `references` [EXTRACTED]
- [[plain_field()]] - `references` [EXTRACTED]
- [[random_part()]] - `references` [EXTRACTED]
- [[random_tree()]] - `references` [EXTRACTED]
- [[sides()]] - `references` [EXTRACTED]
- [[sphere()]] - `references` [EXTRACTED]
- [[surface_cloud()]] - `references` [EXTRACTED]
- [[uint64_t_16]] - `references` [EXTRACTED]
- [[v]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_111