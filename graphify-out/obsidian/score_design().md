---
source_file: "include/fieldgeom/brep/brick_score.h"
type: "code"
community: "Community 111"
location: "L216"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_111
---

# score_design()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_score.h]] · [include/fieldgeom/brep/brick_score.h:216](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_score.h:216)

```cpp
// A quick look at all balls first, and then everything about those that can be the nearest. The
// GPU does many poses in step: they would wait for each other if every ball were done at once.
FG_HD void score_design(const DesignScorer& s, std::uint32_t balls) {
  constexpr std::uint32_t kSome = 32;
  s.ask(0);
  for (std::uint32_t from = 0; from < balls; from += kSome) {
    float least[kSome];
    float room = -kFar;
    V3 from_ball{0.0F, 0.0F, 0.0F};
    const std::uint32_t count = balls - from < kSome ? balls - from : kSome;
    for (std::uint32_t k = 0; k < count; ++k) {
      const Ball& ball = s.body[from + k];
      const V3 centre{ball.x, ball.y, ball.z};
      least[k] = kFar;
      if (from + k == 0 ||
          room - 1.00001F * (norm(centre - from_ball) + ball.radius) > s.o.known.clearance) {
        continue;
      }
      const prim::formula::Slot slot = prim::formula::run(s.design, s.centre(from + k));
      from_ball = centre;
      room = prim::formula::at_least(slot);
      least[k] = s.least(slot, ball.radius);
    }
    while (true) {
      std::uint32_t next = 0;
      for (std::uint32_t k = 1; k < count; ++k) {
        next = least[k] < least[next] ? k : next;
      }
      if (least[next] >= kFar || least[next] > s.o.known.clearance) {
        break;
      }
      s.ask(from + next);
      least[next] = kFar;
    }
  }
}
```
<!-- context:end -->

## Connections
- [[DesignScorer]] - `references` [EXTRACTED]
- [[FG_HD_1]] - `references` [EXTRACTED]
- [[brick_score.h]] - `contains` [EXTRACTED]
- [[score_pose()]] - `calls` [EXTRACTED]
- [[uint32_t_5]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_111