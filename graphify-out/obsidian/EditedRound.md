---
source_file: "include/fieldgeom/feature/edit.h"
type: "code"
community: "Community 278"
location: "L56"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_278
---

# EditedRound

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::feature::EditedRound` · in [[edit.h]] · [include/fieldgeom/feature/edit.h:56](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/feature/edit.h:56)

```cpp
// What one imported feature has become. The book of a shape holds one of these for every
// feature that was edited, in the order of their first edit.
struct EditedRound {
  graph::NodeId solid;             // the node of the imported solid
  RoundFeature imported;           // the feature as it was recognised
  std::vector<RoundFeature> with;  // a hole: the countersinks that go with it
  graph::FeatureId feature;        // the record of the edit among the shape's features
  bool removed = false;
  double radius = 0.0;                      // now
  Vec3 shift;                               // now, from where it was imported
  double over = 0.0;                        // how far a plug reaches into the material, mm
  std::vector<graph::NodeId> plugs;         // placed nodes that take the imported feature away
  std::vector<graph::NodeId> makers;        // placed nodes that make it again
  std::vector<graph::NodeId> plug_leaves;   // the primitives under `plugs`, in their order
  std::vector<graph::NodeId> maker_leaves;  // the primitives under `makers`, in their order
  graph::NodeId below;  // what stood for the solid before this feature was edited
  graph::NodeId first;  // the two nodes that wrap it: `first` takes `below`, `last` takes `first`
  graph::NodeId last;
  friend bool operator==(const EditedRound&, const EditedRound&) = default;
};
```
<!-- context:end -->

## Connections
- [[EditBook]] - `references` [EXTRACTED]
- [[FeatureId]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[RoundFeature]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[below]] - `defines` [EXTRACTED]
- [[edit.h]] - `contains` [EXTRACTED]
- [[feature_4]] - `defines` [EXTRACTED]
- [[first_10]] - `defines` [EXTRACTED]
- [[imported]] - `defines` [EXTRACTED]
- [[last_1]] - `defines` [EXTRACTED]
- [[maker_leaves]] - `defines` [EXTRACTED]
- [[makers_1]] - `defines` [EXTRACTED]
- [[over]] - `defines` [EXTRACTED]
- [[pieces()]] - `references` [EXTRACTED]
- [[plug_leaves]] - `defines` [EXTRACTED]
- [[plugs_1]] - `defines` [EXTRACTED]
- [[radius_5]] - `defines` [EXTRACTED]
- [[removed]] - `defines` [EXTRACTED]
- [[shift]] - `defines` [EXTRACTED]
- [[solid_8]] - `defines` [EXTRACTED]
- [[vector_27]] - `references` [EXTRACTED]
- [[with_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_278