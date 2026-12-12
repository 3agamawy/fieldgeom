---
source_file: "include/fieldgeom/brep/brick_score.h"
type: "code"
community: "Community 82"
location: "L89"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_82
---

# Score

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::Score` · in [[brick_score.h]] · [include/fieldgeom/brep/brick_score.h:89](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_score.h:89)

```cpp
// The clearance of a ball is the distance of its centre less its radius: negative when it cuts in.
// The true least clearance is between at_least and clearance + bound. The gaps of the file come on
// top. at_least is lower than clearance - bound where a face that is not evaluated is near, or
// where balls are outside the cube of the bricks (BrickOptions::margin).
struct Score {
  float clearance = kFar;  // the least that is known. kFar: none is
  float bound = 0.0F;
  float at_least = kFar;
  std::uint32_t pose = kNoPose;  // where it is: which pose, which ball, which face
  std::uint32_t ball = 0;
  std::uint32_t face = 0;
  std::uint32_t solid = 0;                // and of which solid. Their count: of the design
  float gx = 0.0F, gy = 0.0F, gz = 0.0F;  // the way out from there
  std::uint32_t gouging = 0;              // poses with a clearance below -tolerance
  std::uint32_t unsure = 0;               // poses that may be, which nobody can tell
};
```
<!-- context:end -->

## Connections
- [[dot-score()_1]] - `references` [EXTRACTED]
- [[Board]] - `references` [EXTRACTED]
- [[Engine]] - `references` [EXTRACTED]
- [[MotionScore]] - `references` [EXTRACTED]
- [[PoseScore]] - `references` [EXTRACTED]
- [[Runs]] - `references` [EXTRACTED]
- [[ask()_5]] - `references` [EXTRACTED]
- [[at_least_1]] - `defines` [EXTRACTED]
- [[ball_2]] - `defines` [EXTRACTED]
- [[bound_7]] - `defines` [EXTRACTED]
- [[brick_score.h]] - `contains` [EXTRACTED]
- [[clearance_6]] - `defines` [EXTRACTED]
- [[face_42]] - `defines` [EXTRACTED]
- [[gouging_1]] - `defines` [EXTRACTED]
- [[gx_2]] - `defines` [EXTRACTED]
- [[gy_2]] - `defines` [EXTRACTED]
- [[gz_2]] - `defines` [EXTRACTED]
- [[keep_nearest()]] - `references` [EXTRACTED]
- [[key()_2]] - `references` [EXTRACTED]
- [[look_at_designs()]] - `references` [EXTRACTED]
- [[merge()]] - `references` [EXTRACTED]
- [[nearer()]] - `references` [EXTRACTED]
- [[pose_2]] - `defines` [EXTRACTED]
- [[post()_2]] - `references` [EXTRACTED]
- [[score_poses()]] - `references` [EXTRACTED]
- [[solid_15]] - `defines` [EXTRACTED]
- [[uint32_t_5]] - `references` [EXTRACTED]
- [[unsure_4]] - `defines` [EXTRACTED]
- [[whole()_1]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_82