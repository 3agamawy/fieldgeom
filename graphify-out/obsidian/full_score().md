---
source_file: "include/fieldgeom/brep/brick_score.h"
type: "code"
community: "Community 111"
location: "L461"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_111
---

# full_score()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_score.h]] · [include/fieldgeom/brep/brick_score.h:461](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_score.h:461)

```cpp
// First the quick run, then the closer looks at the design, and all of it where that left the pose
// open.
inline PoseScore full_score(const Placed* solids, std::uint32_t count,
                            const prim::formula::View* designs, const Ball* body,
                            std::uint32_t balls, float reach, const Pose& pose) {
  Later later;
  PoseScore o = score_pose<false>(solids, count, designs, body, balls, reach, pose, later);
  if (!is_open(o) &&
      (!needs_look(o, later) || (later.count <= Later::kMost &&
                                 look_closer(designs[pose.design], body, pose, later, count, o)))) {
    return o;
  }
  Later none;
  return score_pose<true>(solids, count, designs, body, balls, reach, pose, none);
}
```
<!-- context:end -->

## Connections
- [[Ball]] - `references` [EXTRACTED]
- [[Placed_3]] - `references` [EXTRACTED]
- [[Pose]] - `references` [EXTRACTED]
- [[PoseScore]] - `references` [EXTRACTED]
- [[TEST()_24]] - `calls` [INFERRED]
- [[View_4]] - `references` [EXTRACTED]
- [[brick_score.h]] - `contains` [EXTRACTED]
- [[check()_4]] - `calls` [INFERRED]
- [[is_open()]] - `calls` [EXTRACTED]
- [[look_closer()]] - `calls` [EXTRACTED]
- [[needs_look()]] - `calls` [EXTRACTED]
- [[score()]] - `calls` [INFERRED]
- [[score_pose()]] - `calls` [EXTRACTED]
- [[uint32_t_7]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_111