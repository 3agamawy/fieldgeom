---
source_file: "include/fieldgeom/brep/brick_score.h"
type: "code"
community: "Community 29"
location: "L34"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_29
---

# Pose

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::Pose` · in [[brick_score.h]] · [include/fieldgeom/brep/brick_score.h:34](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_score.h:34)

```cpp
struct Pose {
  double x, y, z;  // where the origin of the body is
  float turn[4];   // how it is turned: a quaternion w x y z of any length but zero
  std::uint32_t run;
  std::uint32_t unused;
};
```
<!-- context:end -->

## Connections
- [[dot-score()_1]] - `references` [EXTRACTED]
- [[Engine]] - `references` [EXTRACTED]
- [[Motion]] - `references` [EXTRACTED]
- [[Runs]] - `references` [EXTRACTED]
- [[ask()_1]] - `references` [EXTRACTED]
- [[brick_score.h]] - `contains` [EXTRACTED]
- [[check_poses()]] - `references` [EXTRACTED]
- [[full_score()]] - `references` [EXTRACTED]
- [[keep_nearest()]] - `references` [EXTRACTED]
- [[run]] - `defines` [EXTRACTED]
- [[score()]] - `references` [EXTRACTED]
- [[score()_1]] - `references` [EXTRACTED]
- [[score_pose()]] - `references` [EXTRACTED]
- [[score_poses()]] - `references` [EXTRACTED]
- [[settle()_1]] - `references` [EXTRACTED]
- [[turn_3]] - `defines` [EXTRACTED]
- [[uint32_t_37]] - `references` [EXTRACTED]
- [[unused]] - `defines` [EXTRACTED]
- [[x_15]] - `defines` [EXTRACTED]
- [[y_11]] - `defines` [EXTRACTED]
- [[z_15]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_29