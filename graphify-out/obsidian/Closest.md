---
source_file: "include/fieldgeom/query/query.h"
type: "code"
community: "Expected Shell Data"
location: "L25"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Shell_Data
---

# Closest

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::query::Closest` · in [[query.h]] · [include/fieldgeom/query/query.h:25](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/query/query.h:25)

```cpp
struct Closest {
  // True where the result is certified: the witness check found the nearest surface point
  // (docs/ARCHITECTURE.md, section 6.2). The search that finds it everywhere else is not built
  // yet, so elsewhere no point is given.
  bool found = false;
  Vec3 point;                // within point_error of a nearest point of the surface
  double point_error = 0.0;  // mm
  double distance = 0.0;     // from p to the surface, mm, never negative
  double error_bound = 0.0;  // of the distance, with the meaning the status gives it
  eval::PatchId patch;       // the surface the point lies on
  eval::Status status = eval::Status::Unknown;
};
```
<!-- context:end -->

## Connections
- [[PatchId]] - `references` [EXTRACTED]
- [[Status_1]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[closest_point()]] - `references` [EXTRACTED]
- [[distance_5]] - `defines` [EXTRACTED]
- [[error_bound_1]] - `defines` [EXTRACTED]
- [[found_3]] - `defines` [EXTRACTED]
- [[patch_3]] - `defines` [EXTRACTED]
- [[point_8]] - `defines` [EXTRACTED]
- [[point_error]] - `defines` [EXTRACTED]
- [[query.h]] - `contains` [EXTRACTED]
- [[status_6]] - `defines` [EXTRACTED]
- [[write_json()_1]] - `references` [EXTRACTED]
- [[write_text()_1]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Shell_Data