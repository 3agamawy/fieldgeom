---
source_file: "include/fieldgeom/brep/brick_score.h"
type: "code"
community: "Community 111"
location: "L254"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_111
---

# ask()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_score.h]] · [include/fieldgeom/brep/brick_score.h:254](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_score.h:254)

```cpp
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
```
<!-- context:end -->

## Connections
- [[dot-centre()_1]] - `calls` [INFERRED]
- [[FG_HD_MEMBER]] - `references` [EXTRACTED]
- [[brick_score.h]] - `contains` [EXTRACTED]
- [[smaller()]] - `calls` [INFERRED]
- [[uint32_t_6]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_111