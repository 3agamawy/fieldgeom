---
source_file: "include/fieldgeom/brep/brick_score.h"
type: "code"
community: "Community 104"
location: "L162"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_104
---

# add_pose()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_score.h]] · [include/fieldgeom/brep/brick_score.h:162](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_score.h:162)

```cpp
FG_HD Score add_pose(const PoseScore& o, std::uint32_t pose, float tolerance, bool listed) {
  Score s = o.known;
  s.pose = s.clearance < kFar ? pose : kNoPose;
  s.gouging = s.clearance < -tolerance ? 1 : 0;
  const float rest = listed ? o.vague : smaller(o.vague, o.open);
  s.at_least = smaller(s.at_least, rest);
  s.unsure = s.gouging == 0 && rest < -tolerance ? 1 : 0;
  return s;
}
```
<!-- context:end -->

## Connections
- [[FG_HD]] - `references` [EXTRACTED]
- [[PoseScore]] - `references` [EXTRACTED]
- [[TEST()_10]] - `calls` [INFERRED]
- [[brick_score.h]] - `contains` [EXTRACTED]
- [[score()_1]] - `calls` [INFERRED]
- [[score_poses()]] - `calls` [INFERRED]
- [[smaller()]] - `calls` [INFERRED]
- [[uint32_t_3]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_104