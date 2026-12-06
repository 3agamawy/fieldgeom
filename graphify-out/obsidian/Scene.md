---
source_file: "include/fieldgeom/api/scene.h"
type: "code"
community: "Community 61"
location: "L47"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_61
---

# Scene

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Scene` · in [[scene.h]] · [include/fieldgeom/api/scene.h:47](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/scene.h:47)

```cpp
struct Scene {
  io::ImportResult import;
  graph::Graph graph;
  graph::NodeId root;                     // v == 0: the import holds no solid
  std::vector<graph::NodeId> components;  // per component of the assembly. v == 0: holds no solid
  std::vector<SceneSolid> solids;         // in the order of the parts, then of their solids
  std::vector<SceneOccurrence> occurrences;
  // The compiled field. Null when there is nothing to evaluate: the diagnostics say why.
  std::shared_ptr<const compile::Program> program;
  // What building the field found, after the import's own diagnostics: face_set.* for what a
  // solid cannot answer, scene.empty for an import without a solid, scene.too_many_placements,
  // scene.part_not_placed, scene.bad_occurrence.
  Diagnostics diagnostics;
};
```
<!-- context:end -->

## Connections
- [[As built in step 2 an import becomes one field, apiScene]] - `implements` [INFERRED]
- [[Diagnostics]] - `references` [EXTRACTED]
- [[F7 an import becomes one field (apiScene) a FaceSet node per solid, unions for parts and components, a Transform per use]] - `rationale_for` [INFERRED]
- [[Graph]] - `references` [EXTRACTED]
- [[ImportResult]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[SceneOccurrence]] - `references` [EXTRACTED]
- [[SceneSolid]] - `references` [EXTRACTED]
- [[components_1]] - `defines` [EXTRACTED]
- [[diagnostics_3]] - `defines` [EXTRACTED]
- [[graph_3]] - `defines` [EXTRACTED]
- [[import]] - `defines` [EXTRACTED]
- [[occurrences]] - `defines` [EXTRACTED]
- [[program_3]] - `defines` [EXTRACTED]
- [[root_4]] - `defines` [EXTRACTED]
- [[scene.h]] - `contains` [EXTRACTED]
- [[shared_ptr_9]] - `references` [EXTRACTED]
- [[solids_4]] - `defines` [EXTRACTED]
- [[vector_53]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_61