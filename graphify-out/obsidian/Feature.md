---
source_file: "include/fieldgeom/graph/feature.h"
type: "code"
community: "Community 240"
location: "L71"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_240
---

# Feature

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::Feature` · in [[feature.h]] · [include/fieldgeom/graph/feature.h:71](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/graph/feature.h:71)

```cpp
struct Feature {
  FeatureId id;
  std::string name;             // for people: "H1"
  std::string kind;             // a kind of the catalogue below: "hole"
  std::vector<NodeId> makers;   // the nodes it owns: what makes its geometry
  std::vector<FaceName> faces;  // its named faces
  std::vector<FaceRef> inputs;  // the faces of other features it was placed on
  std::vector<Relation> relations;
  std::string note;  // the intent, in words
  bool suppressed = false;
  friend bool operator==(const Feature&, const Feature&) = default;
};
```
<!-- context:end -->

## Connections
- [[dot-feature()]] - `references` [EXTRACTED]
- [[dot-of()_1]] - `references` [EXTRACTED]
- [[DeclareFeature]] - `references` [EXTRACTED]
- [[FaceName]] - `references` [EXTRACTED]
- [[FaceRef]] - `references` [EXTRACTED]
- [[FeatureId]] - `references` [EXTRACTED]
- [[Features]] - `references` [EXTRACTED]
- [[Featuresfind()]] - `references` [EXTRACTED]
- [[Named]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[Relation]] - `references` [EXTRACTED]
- [[SetFeature]] - `references` [EXTRACTED]
- [[faces_9]] - `defines` [EXTRACTED]
- [[feature.h]] - `contains` [EXTRACTED]
- [[id_10]] - `defines` [EXTRACTED]
- [[inputs_1]] - `defines` [EXTRACTED]
- [[kind_13]] - `defines` [EXTRACTED]
- [[makers]] - `defines` [EXTRACTED]
- [[name_20]] - `defines` [EXTRACTED]
- [[note_3]] - `defines` [EXTRACTED]
- [[relations]] - `defines` [EXTRACTED]
- [[string_87]] - `references` [EXTRACTED]
- [[suppressed_1]] - `defines` [EXTRACTED]
- [[vector_114]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_240