---
source_file: "include/fieldgeom/brep/brick_score.h"
type: "code"
community: "Community 111"
location: "L383"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_111
---

# look_closer()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_score.h]] · [include/fieldgeom/brep/brick_score.h:383](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_score.h:383)

```cpp
// The closer looks that score_pose<false> left over. False: one of the balls that it did not ask
// about may be nearer after all, so the pose has to be done anew, with score_pose<true>.
template <prim::formula::Look kLook = prim::formula::kAll>
FG_HD bool look_closer(const prim::formula::View& design, const Ball* body, const Pose& pose,
                       const Later& later, std::uint32_t solids, PoseScore& o) {
  double turn[9];
  turn_of(pose, turn);
  const double place[3] = {pose.x, pose.y, pose.z};
  const DesignScorer s{design, solids, body, place, turn, o};
  float rest = later.rest;
  for (std::uint32_t k = 0; k < later.count && k < Later::kMost; ++k) {
    if (later.least[k] > o.known.clearance - kNoNearer) {
      rest = smaller(rest, later.least[k]);
    } else {
      s.ask<kLook>(later.ball[k]);
    }
  }
  o.known.at_least = smaller(o.known.at_least, smaller(o.vague, rest));
  return rest > o.known.clearance - kNoNearer;
}
```
<!-- context:end -->

## Connections
- [[Ball]] - `references` [EXTRACTED]
- [[FG_HD_1]] - `references` [EXTRACTED]
- [[Later]] - `references` [EXTRACTED]
- [[Pose]] - `references` [EXTRACTED]
- [[PoseScore]] - `references` [EXTRACTED]
- [[View_4]] - `references` [EXTRACTED]
- [[brick_score.h]] - `contains` [EXTRACTED]
- [[full_score()]] - `calls` [EXTRACTED]
- [[smaller()]] - `calls` [INFERRED]
- [[turn_of()]] - `calls` [EXTRACTED]
- [[uint32_t_7]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_111