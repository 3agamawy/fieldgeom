---
source_file: "include/fieldgeom/api/scene.h"
type: "code"
community: "Community 329"
location: "L81"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_329
---

# Scene

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Scene` · in [[scene.h]] · [include/fieldgeom/api/scene.h:81](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/scene.h:81)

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
  // A shape file only. Null for an import.
  std::shared_ptr<const DesignFaces> faces;
  // The same part as one solid with exact distances, for a shape file. The first call works out its
  // faces, which can take a second. Null: there are none, and no_faces() says why. A few places of
  // it can be left open (DesignFaces::whole), and there program knows more.
  std::shared_ptr<const compile::Program> exact() const {
    return faces != nullptr ? faces->get() : nullptr;
  }
  // What to ask about distances. The engine's jobs ask program first where that is quicker.
  std::shared_ptr<const compile::Program> field() const {
    const std::shared_ptr<const compile::Program> e = exact();
    return e != nullptr && faces->whole() ? e : program;
  }
  // scene.no_faces, once the faces were needed and could not be worked out.
  void no_faces(Diagnostics& out) const;
  // What building the field found, after the import's own diagnostics: face_set.* for what a
  // solid cannot answer, scene.empty for an import without a solid, scene.too_many_placements,
  // scene.part_not_placed, scene.bad_occurrence.
  Diagnostics diagnostics;
};
```
<!-- context:end -->

## Connections
- [[dot-exact()_1]] - `method` [EXTRACTED]
- [[dot-field()_1]] - `method` [EXTRACTED]
- [[dot-no_faces()]] - `method` [EXTRACTED]
- [[As built in step 2 an import becomes one field, apiScene]] - `implements` [INFERRED]
- [[DesignFaces]] - `references` [EXTRACTED]
- [[Diagnostics]] - `references` [EXTRACTED]
- [[F7 an import becomes one field (apiScene) a FaceSet node per solid, unions for parts and components, a Transform per use]] - `rationale_for` [INFERRED]
- [[Features_5]] - `references` [EXTRACTED]
- [[Graph]] - `references` [EXTRACTED]
- [[ImportResult]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[Sceneno_faces()]] - `method` [EXTRACTED]
- [[SceneOccurrence]] - `references` [EXTRACTED]
- [[SceneSolid]] - `references` [EXTRACTED]
- [[components_1]] - `defines` [EXTRACTED]
- [[diagnostics_3]] - `defines` [EXTRACTED]
- [[faces_10]] - `defines` [EXTRACTED]
- [[features_6]] - `defines` [EXTRACTED]
- [[graph_4]] - `defines` [EXTRACTED]
- [[import]] - `defines` [EXTRACTED]
- [[occurrences_1]] - `defines` [EXTRACTED]
- [[probe()_1]] - `references` [INFERRED]
- [[program_7]] - `defines` [EXTRACTED]
- [[root_5]] - `defines` [EXTRACTED]
- [[scene.h]] - `contains` [EXTRACTED]
- [[shared_ptr_14]] - `references` [EXTRACTED]
- [[solids_7]] - `defines` [EXTRACTED]
- [[vector_109]] - `references` [EXTRACTED]
- [[view_slices_json()]] - `references` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_329