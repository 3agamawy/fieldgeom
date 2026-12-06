---
source_file: "include/fieldgeom/brep/check.h"
type: "code"
community: "Model Check Results"
location: "L55"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Model_Check_Results
---

# ModelCheck

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::ModelCheck` · in [[check.h]] · [include/fieldgeom/brep/check.h:55](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/check.h:55)

```cpp
struct ModelCheck {
  std::vector<SolidCheck> solids;  // in the order of Model::solids
  double measured_tolerance = 0.0;
  bool has_extent = false;  // false: the model has no vertex
  Vec3 extent_min;          // the box of the vertices. Curved faces can reach beyond it
  Vec3 extent_max;
};
```
<!-- context:end -->

## Connections
- [[Part]] - `references` [EXTRACTED]
- [[SolidCheck]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[check()_1]] - `references` [EXTRACTED]
- [[check.h]] - `contains` [EXTRACTED]
- [[extent_max]] - `defines` [EXTRACTED]
- [[extent_min]] - `defines` [EXTRACTED]
- [[has_extent]] - `defines` [EXTRACTED]
- [[measured_tolerance]] - `defines` [EXTRACTED]
- [[solids_1]] - `defines` [EXTRACTED]
- [[vector_17]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Model_Check_Results