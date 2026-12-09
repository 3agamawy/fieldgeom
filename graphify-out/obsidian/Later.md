---
source_file: "include/fieldgeom/brep/brick_score.h"
type: "code"
community: "Community 111"
location: "L205"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_111
---

# Later

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::Later` · in [[brick_score.h]] · [include/fieldgeom/brep/brick_score.h:205](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_score.h:205)

```cpp
// What a first run leaves over of a pose in a design. The GPU does many poses in step, and they
// would all wait for the few that need a closer look. So those are done by themselves.
struct Later {
  static constexpr std::uint32_t kMost = 6;
  float floor = kFar;       // none of the balls that need a closer look has less clearance
  float rest = kFar;        // nor has any other ball that was not asked about
  std::uint32_t count = 0;  // of those that need it. More than kMost: the pose is done anew
  std::uint32_t ball[kMost] = {};
  float least[kMost] = {};  // their clearance is no less

  FG_HD_MEMBER void add(std::uint32_t i, float clearance) {
    floor = smaller(floor, clearance);
    for (std::uint32_t k = 0; k < kMost; ++k) {  // no index that the GPU would need memory for
      if (k == count) {
        ball[k] = i;
        least[k] = clearance;
      }
    }
    ++count;
  }
};
```
<!-- context:end -->

## Connections
- [[dot-add()_10]] - `method` [EXTRACTED]
- [[Saved]] - `references` [EXTRACTED]
- [[ball_1]] - `defines` [EXTRACTED]
- [[brick_score.h]] - `contains` [EXTRACTED]
- [[count_1]] - `defines` [EXTRACTED]
- [[floor]] - `defines` [EXTRACTED]
- [[kMost]] - `defines` [EXTRACTED]
- [[least]] - `defines` [EXTRACTED]
- [[look_closer()]] - `references` [EXTRACTED]
- [[needs_look()]] - `references` [EXTRACTED]
- [[rest]] - `defines` [EXTRACTED]
- [[score_design()]] - `references` [EXTRACTED]
- [[score_pose()]] - `references` [EXTRACTED]
- [[uint32_t_7]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_111