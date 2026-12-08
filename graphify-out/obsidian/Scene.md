---
source_file: "include/fieldgeom/api/scene.h"
type: "code"
community: "Community 44"
location: "L48"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_44
---

# Scene

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Scene` · in [[scene.h]] · [include/fieldgeom/api/scene.h:48](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/scene.h:48)

```cpp
struct Scene {
  io::ImportResult import;
  graph::Graph graph;
  graph::NodeId root;  // v == 0: the import holds no solid
  // What the graph's nodes are called as a design: features, their face names and datums. Only
  // a shape file holds any. An import starts with none, and every face of it is unrecognised.
  graph::Features features;
  std::vector<graph::NodeId> components;  // per component of the assembly. v == 0: holds no solid
  std::vector<SceneSolid> solids;         // in the order of the parts, then of their solids
  std::vector<SceneOccurrence> occurrences;
  // The compiled field. Null when there is nothing to evaluate: the diagnostics say why.
  std::shared_ptr<const compile::Program> program;
  // A shape file only: the same part as one solid with exact distances
  // (fieldgeom/boundary/table.h). Null when its faces could not be worked out: scene.no_faces in
  // the diagnostics says why.
  std::shared_ptr<const compile::Program> exact;
  // What to ask about distances. The engine's jobs ask program first where that is quicker.
  const std::shared_ptr<const compile::Program>& field() const {
    return exact != nullptr ? exact : program;
  }
  // What building the field found, after the import's own diagnostics: face_set.* for what a
  // solid cannot answer, scene.empty for an import without a solid, scene.too_many_placements,
  // scene.part_not_placed, scene.bad_occurrence.
  Diagnostics diagnostics;
};
```
<!-- context:end -->

## Connections
- [[dot-field()_1]] - `method` [EXTRACTED]
- [[As built in step 2 an import becomes one field, apiScene]] - `implements` [INFERRED]
- [[Diagnostics]] - `references` [EXTRACTED]
- [[F7 an import becomes one field (apiScene) a FaceSet node per solid, unions for parts and components, a Transform per use]] - `rationale_for` [INFERRED]
- [[Features_5]] - `references` [EXTRACTED]
- [[Graph]] - `references` [EXTRACTED]
- [[ImportResult]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[SceneOccurrence]] - `references` [EXTRACTED]
- [[SceneSolid]] - `references` [EXTRACTED]
- [[components_1]] - `defines` [EXTRACTED]
- [[diagnostics_5]] - `defines` [EXTRACTED]
- [[exact_6]] - `defines` [EXTRACTED]
- [[features_6]] - `defines` [EXTRACTED]
- [[graph_4]] - `defines` [EXTRACTED]
- [[import]] - `defines` [EXTRACTED]
- [[occurrences_1]] - `defines` [EXTRACTED]
- [[program_5]] - `defines` [EXTRACTED]
- [[root_6]] - `defines` [EXTRACTED]
- [[scene.h]] - `contains` [EXTRACTED]
- [[shared_ptr_18]] - `references` [EXTRACTED]
- [[solids_5]] - `defines` [EXTRACTED]
- [[vector_52]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_44