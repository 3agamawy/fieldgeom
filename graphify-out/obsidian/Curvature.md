---
source_file: "include/fieldgeom/query/curvature.h"
type: "code"
community: "Community 299"
location: "L48"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_299
---

# Curvature

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::query::Curvature` · in [[querycurvature.h]] · [include/fieldgeom/query/curvature.h:48](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/query/curvature.h:48)

```cpp
struct Curvature {
  bool found = false;
  CurvatureBy by = CurvatureBy::None;
  double k1 = 0.0;  // 1/mm, k1 >= k2
  double k2 = 0.0;
  Vec3 d1;      // of length 1, along the surface: the direction of k1
  Vec3 d2;      // and of k2
  Vec3 normal;  // of length 1, out of the material
  Vec3 point;   // the point of the surface the answer is for
  PatchId patch;
  double off = 0.0;  // how far the point asked about was from the surface, mm
  eval::Status status = eval::Status::Unknown;  // of the field's answer at the point
  // What the second order cost: evaluations of the one winning piece. 1 for a closed form or for
  // second derivatives, 4 for differences, 0 without an answer. Never a walk over the tree.
  std::uint32_t evaluations = 0;
  std::string why;  // not found: why

  // The radius that goes with a curvature, mm. Infinite for a flat direction. Negative: hollow.
  static double radius(double k) { return 1.0 / k; }
};
```
<!-- context:end -->

## Connections
- [[dot-radius()_2]] - `method` [EXTRACTED]
- [[CurvatureBy]] - `references` [EXTRACTED]
- [[PatchId]] - `references` [EXTRACTED]
- [[Status_13]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[by_3]] - `defines` [EXTRACTED]
- [[d1]] - `defines` [EXTRACTED]
- [[d2]] - `defines` [EXTRACTED]
- [[evaluations]] - `defines` [EXTRACTED]
- [[found_8]] - `defines` [EXTRACTED]
- [[k1]] - `defines` [EXTRACTED]
- [[k2]] - `defines` [EXTRACTED]
- [[normal_8]] - `defines` [EXTRACTED]
- [[off_5]] - `defines` [EXTRACTED]
- [[patch_8]] - `defines` [EXTRACTED]
- [[point_11]] - `defines` [EXTRACTED]
- [[querycurvature.h]] - `contains` [EXTRACTED]
- [[status_12]] - `defines` [EXTRACTED]
- [[string_83]] - `references` [EXTRACTED]
- [[uint32_t_96]] - `references` [EXTRACTED]
- [[why_4]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_299