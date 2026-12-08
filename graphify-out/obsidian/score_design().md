---
source_file: "include/fieldgeom/brep/brick_score.h"
type: "code"
community: "Community 111"
location: "L305"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_111
---

# score_design()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_score.h]] · [include/fieldgeom/brep/brick_score.h:305](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_score.h:305)

```cpp
// A quick look at all balls first, and then everything about those that can be the nearest. With
// kQuick the ones that need a closer look go into `later`, and nothing is known yet of how near
// they are. Then balls that have kGuess more clearance than such a one has at least are left out:
// most of the time they are farther off.
template <prim::formula::Look kLook>
FG_HD void score_design(const DesignScorer& s, std::uint32_t balls, Later& later) {
  constexpr std::uint32_t kSome = 32;
  constexpr float kGuess = 1.0F;
  const auto ask = [&](std::uint32_t i) {
    const float least = s.ask<kLook>(i);
    if (least < kFar) {
      later.add(i, least);
    }
  };
  // Who has more clearance than this does not matter.
  const auto bar = [&] { return smaller(s.o.known.clearance, later.floor + kGuess); };
  ask(0);
  QuickPlace quick;
  for (int i = 0; i < 3; ++i) {
    quick.at[i] = static_cast<float>(s.place[i] - s.design.centre[i]);
  }
  for (int i = 0; i < 9; ++i) {
    quick.turn[i] = static_cast<float>(s.turn[i]);
  }
  for (std::uint32_t from = 0; from < balls; from += kSome) {
    float least[kSome];
    float room = -kFar;
    V3 from_ball{0.0F, 0.0F, 0.0F};
    const std::uint32_t count = balls - from < kSome ? balls - from : kSome;
    for (std::uint32_t k = 0; k < count; ++k) {
      const Ball& ball = s.body[from + k];
      const V3 centre{ball.x, ball.y, ball.z};
      least[k] = kFar;
      if (from + k == 0) {
        continue;
      }
      const float seen = room - 1.00001F * (norm(centre - from_ball) + ball.radius);
      if (seen > bar()) {
        later.rest = smaller(later.rest, seen);
        continue;
      }
      float off = 0.0F;
      const prim::formula::Point p = quick.centre(ball, off);
      const prim::formula::Slot slot = prim::formula::run(s.design, p);
      from_ball = centre;
      room = prim::formula::at_least(slot) - off;
      least[k] = s.least(slot, ball.radius) - off;
    }
    while (true) {
      std::uint32_t next = 0;
      for (std::uint32_t k = 1; k < count; ++k) {
        next = least[k] < least[next] ? k : next;
      }
      if (least[next] >= kFar || least[next] > bar() - kNoNearer) {
        later.rest = smaller(later.rest, least[next]);
        break;
      }
      least[next] = kFar;
      ask(from + next);
    }
  }
}
```
<!-- context:end -->

## Connections
- [[DesignScorer]] - `references` [EXTRACTED]
- [[FG_HD_1]] - `references` [EXTRACTED]
- [[Later]] - `references` [EXTRACTED]
- [[QuickPlace]] - `references` [INFERRED]
- [[brick_score.h]] - `contains` [EXTRACTED]
- [[score_pose()]] - `calls` [EXTRACTED]
- [[smaller()]] - `calls` [INFERRED]
- [[uint32_t_3]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_111