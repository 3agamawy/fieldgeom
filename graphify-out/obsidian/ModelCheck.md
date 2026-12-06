---
source_file: "include/fieldgeom/brep/check.h"
type: "code"
community: "Byte Sources"
location: "L55"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Byte_Sources
---

# ModelCheck

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::ModelCheck` · in [[brepcheck.h]] · [include/fieldgeom/brep/check.h:55](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/check.h:55)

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
- [[brepcheck.h]] - `contains` [EXTRACTED]
- [[check()_1]] - `references` [EXTRACTED]
- [[extent_max]] - `defines` [EXTRACTED]
- [[extent_min]] - `defines` [EXTRACTED]
- [[has_extent]] - `defines` [EXTRACTED]
- [[measured_tolerance_1]] - `defines` [EXTRACTED]
- [[solids_6]] - `defines` [EXTRACTED]
- [[vector_42]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Byte_Sources