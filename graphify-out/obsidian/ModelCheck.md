---
source_file: "include/fieldgeom/brep/check.h"
type: "code"
community: "Community 61"
location: "L67"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_61
---

# ModelCheck

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::ModelCheck` · in [[brepcheck.h]] · [include/fieldgeom/brep/check.h:67](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/check.h:67)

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
- [[check()]] - `references` [EXTRACTED]
- [[extent_max]] - `defines` [EXTRACTED]
- [[extent_min]] - `defines` [EXTRACTED]
- [[has_extent]] - `defines` [EXTRACTED]
- [[measured_tolerance_1]] - `defines` [EXTRACTED]
- [[solids_11]] - `defines` [EXTRACTED]
- [[vector_103]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_61