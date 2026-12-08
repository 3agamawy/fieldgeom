---
source_file: "include/fieldgeom/brep/brick_score.h"
type: "code"
community: "Community 111"
location: "L253"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_111
---

# score_pose()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_score.h]] · [include/fieldgeom/brep/brick_score.h:253](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_score.h:253)

```cpp
// `reach`: reach_of(body). `designs` can be null.
template <bool kFine>
FG_HD PoseScore score_pose(const Placed* solids, std::uint32_t count,
                           const prim::formula::View* designs, const Ball* body,
                           std::uint32_t balls, float reach, const Pose& pose) {
  const double w = static_cast<double>(pose.turn[0]);
  const double x = static_cast<double>(pose.turn[1]);
  const double y = static_cast<double>(pose.turn[2]);
  const double z = static_cast<double>(pose.turn[3]);
  const double s = 2.0 / (w * w + x * x + y * y + z * z);
  const double turn[9] = {
      1.0 - s * (y * y + z * z), s * (x * y - w * z),       s * (x * z + w * y),
      s * (x * y + w * z),       1.0 - s * (x * x + z * z), s * (y * z - w * x),
      s * (x * z - w * y),       s * (y * z + w * x),       1.0 - s * (x * x + y * y)};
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
      score_solid<kFine>(solid, i, body, balls, place, turn, o);
      continue;
    }
    double turned[9];
    for (int r = 0; r < 3; ++r) {
      for (int c = 0; c < 3; ++c) {
        turned[3 * r + c] = solid.turn[3 * r] * turn[c] + solid.turn[3 * r + 1] * turn[3 + c] +
                            solid.turn[3 * r + 2] * turn[6 + c];
      }
    }
    score_solid<kFine>(solid, i, body, balls, place, turned, o);
  }
  if (designs != nullptr) {
    const prim::formula::View design = designs[pose.design];
    const double place[3] = {pose.x, pose.y, pose.z};
    score_design(DesignScorer{design, count, body, place, turn, o}, balls);
  }
  o.known.at_least = smaller(o.known.at_least, o.vague);
  return o;
}
```
<!-- context:end -->

## Connections
- [[Ball]] - `references` [EXTRACTED]
- [[FG_HD_1]] - `references` [EXTRACTED]
- [[Placed_4]] - `references` [EXTRACTED]
- [[Pose]] - `references` [EXTRACTED]
- [[View_3]] - `references` [EXTRACTED]
- [[brick_score.h]] - `contains` [EXTRACTED]
- [[from_box()]] - `calls` [INFERRED]
- [[full_score()]] - `calls` [EXTRACTED]
- [[score_design()]] - `calls` [EXTRACTED]
- [[score_solid()]] - `calls` [EXTRACTED]
- [[smaller()]] - `calls` [INFERRED]
- [[uint32_t_5]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_111