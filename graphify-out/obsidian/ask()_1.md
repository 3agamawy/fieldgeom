---
source_file: "include/fieldgeom/brep/brick_score.h"
type: "code"
community: "Community 111"
location: "L190"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_111
---

# ask()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_score.h]] · [include/fieldgeom/brep/brick_score.h:190](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_score.h:190)

```cpp
  // Everything that can be said about ball i.
  FG_HD_MEMBER void ask(std::uint32_t i) const {
    namespace f = prim::formula;
    const f::Point p = centre(i);
    const f::Answer a = f::evaluate(design, p);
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
    float& into = exact ? o.known.at_least : o.vague;
    into = smaller(into, a.lo > -kFar ? (a.lo - radius) - 4.8e-7F * (size(a.lo) + radius) : -kFar);
  }
```
<!-- context:end -->

## Connections
- [[FG_HD_MEMBER]] - `references` [EXTRACTED]
- [[brick_score.h]] - `contains` [EXTRACTED]
- [[size_2]] - `calls` [INFERRED]
- [[smaller()]] - `calls` [INFERRED]
- [[uint32_t_5]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_111