---
source_file: "include/fieldgeom/brep/brick_score.h"
type: "code"
community: "Community 111"
location: "L43"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_111
---

# Pose

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::Pose` · in [[brick_score.h]] · [include/fieldgeom/brep/brick_score.h:43](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_score.h:43)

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
- [[Case_2]] - `references` [EXTRACTED]
- [[Engine]] - `references` [EXTRACTED]
- [[Motion]] - `references` [EXTRACTED]
- [[Motions]] - `references` [EXTRACTED]
- [[Runs]] - `references` [EXTRACTED]
- [[ask()_3]] - `references` [EXTRACTED]
- [[brick_score.h]] - `contains` [EXTRACTED]
- [[design_3]] - `defines` [EXTRACTED]
- [[full_score()]] - `references` [EXTRACTED]
- [[look_closer()]] - `references` [EXTRACTED]
- [[passes()]] - `references` [EXTRACTED]
- [[pose_of()]] - `references` [EXTRACTED]
- [[run]] - `defines` [EXTRACTED]
- [[score_pose()]] - `references` [EXTRACTED]
- [[turn_1]] - `defines` [EXTRACTED]
- [[turn_of()]] - `references` [EXTRACTED]
- [[uint32_t_5]] - `references` [EXTRACTED]
- [[x_1]] - `defines` [EXTRACTED]
- [[y_1]] - `defines` [EXTRACTED]
- [[z_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_111