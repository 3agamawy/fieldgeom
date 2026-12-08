---
source_file: "include/fieldgeom/brep/brick_score.h"
type: "code"
community: "Community 111"
location: "L348"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_111
---

# full_score()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_score.h]] · [include/fieldgeom/brep/brick_score.h:348](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_score.h:348)

```cpp
// First without the second look, and then with it where that left the pose open.
inline PoseScore full_score(const Placed* solids, std::uint32_t count,
                            const prim::formula::View* designs, const Ball* body,
                            std::uint32_t balls, float reach, const Pose& pose) {
  const PoseScore o = score_pose<false>(solids, count, designs, body, balls, reach, pose);
  return is_open(o) ? score_pose<true>(solids, count, designs, body, balls, reach, pose) : o;
}
```
<!-- context:end -->

## Connections
- [[Ball]] - `references` [EXTRACTED]
- [[Placed_3]] - `references` [EXTRACTED]
- [[Pose]] - `references` [EXTRACTED]
- [[PoseScore]] - `references` [EXTRACTED]
- [[TEST()_20]] - `calls` [INFERRED]
- [[View_2]] - `references` [EXTRACTED]
- [[brick_score.h]] - `contains` [EXTRACTED]
- [[check()_4]] - `calls` [INFERRED]
- [[is_open()]] - `calls` [EXTRACTED]
- [[score()]] - `calls` [INFERRED]
- [[score_pose()]] - `calls` [EXTRACTED]
- [[uint32_t_4]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_111