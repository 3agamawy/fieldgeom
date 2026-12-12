---
source_file: "include/fieldgeom/graph/graph.h"
type: "code"
community: "Community 35"
location: "L50"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_35
---

# NodeId

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::NodeId` · in [[graph.h]] · [include/fieldgeom/graph/graph.h:50](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/graph/graph.h:50)

```cpp
// Ids are given out once, in increasing order, and never reused, so they survive edits.
struct NodeId {
  std::uint64_t v = 0;
  friend constexpr auto operator<=>(const NodeId&, const NodeId&) = default;
};
```
<!-- context:end -->

## Connections
- [[dot-build()_3]] - `references` [EXTRACTED]
- [[dot-instance_of()]] - `references` [EXTRACTED]
- [[dot-lower()]] - `references` [EXTRACTED]
- [[dot-of()]] - `references` [EXTRACTED]
- [[dot-unite()]] - `references` [EXTRACTED]
- [[Block]] - `references` [EXTRACTED]
- [[Builder_4]] - `references` [EXTRACTED]
- [[Context_1]] - `references` [EXTRACTED]
- [[Design]] - `references` [EXTRACTED]
- [[Design_1]] - `references` [EXTRACTED]
- [[EditBook]] - `references` [EXTRACTED]
- [[EditedRound]] - `references` [EXTRACTED]
- [[FaceFrom]] - `references` [EXTRACTED]
- [[FaceOrigin]] - `references` [EXTRACTED]
- [[Feature]] - `references` [EXTRACTED]
- [[Graphactive_inputs()]] - `references` [EXTRACTED]
- [[Graphadd()]] - `references` [EXTRACTED]
- [[Graphadd_face_set()]] - `references` [EXTRACTED]
- [[Graphadd_sweep()]] - `references` [EXTRACTED]
- [[Graphclassify()]] - `references` [EXTRACTED]
- [[Graphfind()]] - `references` [EXTRACTED]
- [[Graphvalidate()]] - `references` [EXTRACTED]
- [[Graphwithout_node()]] - `references` [EXTRACTED]
- [[InstanceInfo]] - `references` [EXTRACTED]
- [[Leaf]] - `references` [EXTRACTED]
- [[Lowering]] - `references` [EXTRACTED]
- [[Node]] - `references` [EXTRACTED]
- [[Pair]] - `references` [EXTRACTED]
- [[Part_8]] - `references` [EXTRACTED]
- [[Placed_2]] - `references` [EXTRACTED]
- [[RemoveNode]] - `references` [EXTRACTED]
- [[Scene]] - `references` [EXTRACTED]
- [[Scene_1]] - `references` [EXTRACTED]
- [[SceneOccurrence]] - `references` [EXTRACTED]
- [[SceneSolid]] - `references` [EXTRACTED]
- [[SetRoot]] - `references` [EXTRACTED]
- [[SetSuppressed]] - `references` [EXTRACTED]
- [[Shape]] - `references` [EXTRACTED]
- [[Stock]] - `references` [EXTRACTED]
- [[StockStock()]] - `references` [EXTRACTED]
- [[Twin]] - `references` [EXTRACTED]
- [[box()_1]] - `references` [EXTRACTED]
- [[box()_2]] - `references` [EXTRACTED]
- [[box_between()]] - `references` [EXTRACTED]
- [[build()]] - `references` [EXTRACTED]
- [[changes_sign_near()]] - `references` [EXTRACTED]
- [[codes()_1]] - `references` [EXTRACTED]
- [[collect()]] - `references` [EXTRACTED]
- [[combine()]] - `references` [EXTRACTED]
- [[compile()]] - `references` [EXTRACTED]
- [[cone()]] - `references` [EXTRACTED]
- [[cube()]] - `references` [EXTRACTED]
- [[cylinder()]] - `references` [EXTRACTED]
- [[cylinder_at()]] - `references` [EXTRACTED]
- [[find_edit()]] - `references` [EXTRACTED]
- [[fingerprint()_1]] - `references` [EXTRACTED]
- [[graph.h]] - `contains` [EXTRACTED]
- [[half_space()]] - `references` [EXTRACTED]
- [[has_kind()]] - `references` [EXTRACTED]
- [[leaf()]] - `references` [EXTRACTED]
- [[loaded()_2]] - `references` [EXTRACTED]
- [[local()]] - `references` [EXTRACTED]
- [[made()_1]] - `references` [EXTRACTED]
- [[made()]] - `references` [EXTRACTED]
- [[made()_2]] - `references` [EXTRACTED]
- [[made()_3]] - `references` [EXTRACTED]
- [[made()_4]] - `references` [EXTRACTED]
- [[moved()_2]] - `references` [EXTRACTED]
- [[node_text()_1]] - `references` [EXTRACTED]
- [[node_text()]] - `references` [EXTRACTED]
- [[nodes_under()]] - `references` [EXTRACTED]
- [[part_twin()]] - `references` [EXTRACTED]
- [[place()_1]] - `references` [EXTRACTED]
- [[placed()_1]] - `references` [EXTRACTED]
- [[placed()]] - `references` [EXTRACTED]
- [[placed()_4]] - `references` [EXTRACTED]
- [[placed()_3]] - `references` [EXTRACTED]
- [[placed_primitives()]] - `references` [EXTRACTED]
- [[plain_field()]] - `references` [EXTRACTED]
- [[plan_edit()]] - `references` [EXTRACTED]
- [[random_design()]] - `references` [EXTRACTED]
- [[random_part()]] - `references` [EXTRACTED]
- [[random_tree()]] - `references` [EXTRACTED]
- [[reaches()]] - `references` [EXTRACTED]
- [[sides()]] - `references` [EXTRACTED]
- [[sphere()]] - `references` [EXTRACTED]
- [[surface_cloud()]] - `references` [EXTRACTED]
- [[uint64_t_46]] - `references` [EXTRACTED]
- [[v_11]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_35