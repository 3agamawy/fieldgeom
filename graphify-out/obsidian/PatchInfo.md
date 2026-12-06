---
source_file: "include/fieldgeom/api/scene.h"
type: "code"
community: "Real Files Tests"
location: "L83"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Real_Files_Tests
---

# PatchInfo

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::PatchInfo` · in [[scene.h]] · [include/fieldgeom/api/scene.h:83](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/scene.h:83)

```cpp
// What a patch is, in the words of the file.
struct PatchInfo {
  bool known = false;       // false: the patch does not belong to a solid of this scene
  std::uint32_t part = 0;   // index into ImportResult::parts
  std::uint32_t solid = 0;  // index into the part's Model::solids
  std::uint32_t face = 0;   // index into the part's Model::faces
  bool has_face = false;    // false: the result names no face (far from every face, or unknown)
  std::uint32_t root = kNoComponent;  // the root component the patch is under, when there is one
  std::vector<std::uint32_t> path;    // indices into Scene::occurrences, from the root down
};
```
<!-- context:end -->

## Connections
- [[F4 PatchId.face of an imported solid is the index of the face in the part's model]] - `rationale_for` [INFERRED]
- [[Named]] - `references` [EXTRACTED]
- [[describe()]] - `references` [EXTRACTED]
- [[face_2]] - `defines` [EXTRACTED]
- [[has_face]] - `defines` [EXTRACTED]
- [[known]] - `defines` [EXTRACTED]
- [[part_1]] - `defines` [EXTRACTED]
- [[path_2]] - `defines` [EXTRACTED]
- [[path_text()]] - `references` [EXTRACTED]
- [[root_1]] - `defines` [EXTRACTED]
- [[scene.h]] - `contains` [EXTRACTED]
- [[solid_5]] - `defines` [EXTRACTED]
- [[uint32_t_7]] - `references` [EXTRACTED]
- [[vector_2]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Real_Files_Tests