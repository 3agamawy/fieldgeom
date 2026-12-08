---
source_file: "include/fieldgeom/brep/brick_score.h"
type: "code"
community: "Community 111"
location: "L230"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_111
---

# least()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_score.h]] · [include/fieldgeom/brep/brick_score.h:230](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_score.h:230)

```cpp
// The same for a design. Score::face is then 32 * step + face of its formula.
struct DesignScorer {
  const prim::formula::View& design;
  std::uint32_t number;
  const Ball* body;
  const double* place;
  const double* turn;
  PoseScore& o;

  FG_HD_MEMBER prim::formula::Point centre(std::uint32_t i) const {
    const double b[3] = {static_cast<double>(body[i].x), static_cast<double>(body[i].y),
                         static_cast<double>(body[i].z)};
    return prim::formula::point(design,
                                place[0] + (turn[0] * b[0] + turn[1] * b[1] + turn[2] * b[2]),
                                place[1] + (turn[3] * b[0] + turn[4] * b[1] + turn[5] * b[2]),
                                place[2] + (turn[6] * b[0] + turn[7] * b[1] + turn[8] * b[2]));
  }
  // No less than this is the clearance of a ball of which run() says `s`.
  FG_HD_MEMBER float least(const prim::formula::Slot& s, float radius) const {
    const float lo = prim::formula::at_least(s);
    return lo > -kFar ? (lo - radius) - 4.8e-7F * (size(lo) + radius) : -kFar;
  }
  // Everything that can be said about ball i. Where that needs a closer look than kQuick, the least
  // clearance that it can have, or else kFar.
  template <prim::formula::Look kLook>
  FG_HD_MEMBER float ask(std::uint32_t i) const {
    namespace f = prim::formula;
    const f::Point p = centre(i);
    const f::Answer a = f::evaluate<kLook>(design, p);
    const float radius = body[i].radius;
    const bool exact = a.state == f::kExact;
    if (a.hi < kFar) {
      const float at = exact ? 0.5F * (a.hi + a.lo) : a.hi;
      const float clearance = (at - radius) + 0.0F;
      if (clearance < o.known.clearance) {
        o.known.clearance = clearance;
        o.known.bound = (exact ? 0.5F * (a.hi - a.lo) : 0.0F) + 4.8e-7F * (size(at) + radius);
        o.known.ball = i;
        o.known.face = 32U * a.step + a.face;
        o.known.gx = a.gx;
        o.known.gy = a.gy;
        o.known.gz = a.gz;
        o.known.solid = number;
      }
    }
    const float least = a.lo > -kFar ? (a.lo - radius) - 4.8e-7F * (size(a.lo) + radius) : -kFar;
    if constexpr (kLook == f::kQuick) {
      if (!exact) {
        return least;
      }
    }
    float& into = exact ? o.known.at_least : o.vague;
    into = smaller(into, least);
    return kFar;
  }
};
```
<!-- context:end -->

## Connections
- [[dot-size()_1]] - `calls` [INFERRED]
- [[Slot_3]] - `references` [EXTRACTED]
- [[brick_score.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_111