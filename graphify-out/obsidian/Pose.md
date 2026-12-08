---
source_file: "include/fieldgeom/brep/brick_score.h"
type: "code"
community: "Community 29"
location: "L42"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_29
---

# Pose

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::Pose` · in [[brick_score.h]] · [include/fieldgeom/brep/brick_score.h:42](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_score.h:42)

```cpp
struct Pose {
  double x, y, z;  // where the origin of the body is
  float turn[4];   // how it is turned: a quaternion w x y z of any length but zero
  std::uint32_t run;
  std::uint32_t design;  // which one of the designs. Without designs it means nothing
};
```
<!-- context:end -->

## Connections
- [[dot-keep()_2]] - `references` [EXTRACTED]
- [[dot-score()_1]] - `references` [EXTRACTED]
- [[Case_2]] - `references` [EXTRACTED]
- [[Engine]] - `references` [EXTRACTED]
- [[Motion]] - `references` [EXTRACTED]
- [[Runs]] - `references` [EXTRACTED]
- [[ask()_2]] - `references` [EXTRACTED]
- [[brick_score.h]] - `contains` [EXTRACTED]
- [[check_poses()]] - `references` [EXTRACTED]
- [[design]] - `defines` [EXTRACTED]
- [[full_score()]] - `references` [EXTRACTED]
- [[keep_nearest()]] - `references` [EXTRACTED]
- [[passes()]] - `references` [EXTRACTED]
- [[run]] - `defines` [EXTRACTED]
- [[score()]] - `references` [EXTRACTED]
- [[score()_1]] - `references` [EXTRACTED]
- [[score_pose()]] - `references` [EXTRACTED]
- [[score_poses()]] - `references` [EXTRACTED]
- [[settle()_1]] - `references` [EXTRACTED]
- [[turn_5]] - `defines` [EXTRACTED]
- [[uint32_t_5]] - `references` [EXTRACTED]
- [[x_16]] - `defines` [EXTRACTED]
- [[y_13]] - `defines` [EXTRACTED]
- [[z_15]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_29