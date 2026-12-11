---
source_file: "include/fieldgeom/brep/brick_score.h"
type: "code"
community: "Community 111"
location: "L404"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_111
---

# score_pose()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_score.h]] · [include/fieldgeom/brep/brick_score.h:404](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_score.h:404)

```cpp
// `reach`: reach_of(body). `designs` can be null. Without kFine it leaves things over: `later`, and
// what is_open() says.
template <bool kFine, bool kPatches = true>
FG_HD PoseScore score_pose(const Placed* solids, std::uint32_t count,
                           const prim::formula::View* designs, const Ball* body,
                           std::uint32_t balls, float reach, const Pose& pose, Later& later) {
  double turn[9];
  turn_of(pose, turn);
  PoseScore o;
  for (std::uint32_t i = 0; i < count; ++i) {
    const Placed solid = solids[i];  // a copy: the card keeps it at hand
    double place[3];
    brick::into(solid, pose.x, pose.y, pose.z, place);
    // A solid that is farther off than the nearest thing so far is not asked.
    if (count > 1 && from_box(solid, place) - reach > o.known.clearance) {
      continue;
    }
    if (solid.still != 0) {
      score_solid<kFine, kPatches>(solid, i, body, balls, place, turn, o);
      continue;
    }
    double turned[9];
    for (int r = 0; r < 3; ++r) {
      for (int c = 0; c < 3; ++c) {
        turned[3 * r + c] = solid.turn[3 * r] * turn[c] + solid.turn[3 * r + 1] * turn[3 + c] +
                            solid.turn[3 * r + 2] * turn[6 + c];
      }
    }
    score_solid<kFine, kPatches>(solid, i, body, balls, place, turned, o);
  }
  if (designs != nullptr) {
    const prim::formula::View design = designs[pose.design];
    const double place[3] = {pose.x, pose.y, pose.z};
    score_design<kFine ? prim::formula::kAll : prim::formula::kQuick>(
        DesignScorer{design, count, body, place, turn, o}, balls, later);
    if (needs_look(o, later)) {
      return o;
    }
    o.known.at_least = smaller(o.known.at_least, later.rest);
  }
  o.known.at_least = smaller(o.known.at_least, o.vague);
  return o;
}
```
<!-- context:end -->

## Connections
- [[Ball]] - `references` [EXTRACTED]
- [[FG_HD_1]] - `references` [EXTRACTED]
- [[Later]] - `references` [EXTRACTED]
- [[Placed_3]] - `references` [EXTRACTED]
- [[Pose]] - `references` [EXTRACTED]
- [[View_4]] - `references` [EXTRACTED]
- [[brick_score.h]] - `contains` [EXTRACTED]
- [[from_box()]] - `calls` [INFERRED]
- [[full_score()]] - `calls` [EXTRACTED]
- [[needs_look()]] - `calls` [EXTRACTED]
- [[score_design()]] - `calls` [EXTRACTED]
- [[score_solid()]] - `calls` [EXTRACTED]
- [[smaller()]] - `calls` [INFERRED]
- [[turn_of()]] - `calls` [EXTRACTED]
- [[uint32_t_5]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_111