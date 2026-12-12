---
source_file: "include/fieldgeom/prim/formula.h"
type: "code"
community: "Community 147"
location: "L510"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_147
---

# beside()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primformula.h]] · [include/fieldgeom/prim/formula.h:510](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula.h:510)

```cpp
// Inside a hole, with the nearest place on a flat end or side: how near the rest of its wall is.
FG_HOT float beside(const Step& l, V q, std::uint32_t face) {
  const float* k = l.k;
  switch (l.shape) {
    case 0:
      return kFar;
    case 2: {
      float second = kFar;
      const float c[3] = {q.x, q.y, q.z};
      for (std::uint32_t i = 0; i < 6; ++i) {
        const float d = -beyond(l, (i & 1U) != 0U ? c[i / 2] : -c[i / 2], k[i / 2], i);
        second = i == face ? second : min_of(second, d);
      }
      return second;
    }
    case 3:
      return face == 0U ? -kFar : k[0] - length(q.x, q.y);
    case 5: {
      const float run = k[1] - k[0];
      const float rise = 2.0F * k[2];
      const float out = (length(q.x, q.y) - k[0]) * rise - (q.z + k[2]) * run;
      return face == 0U ? -kFar : -out / length(run, rise);
    }
    case kPlate:
      return face == 1U   ? -around_low_end(l, outline(k, q), q)
             : face == 0U ? -outline(k, q) - l.round
                          : -kFar;
    default:
      return -kFar;
  }
}
```
<!-- context:end -->

## Connections
- [[FG_HOT_1]] - `references` [EXTRACTED]
- [[Step]] - `references` [EXTRACTED]
- [[V]] - `references` [EXTRACTED]
- [[around_low_end()]] - `calls` [EXTRACTED]
- [[beyond()_1]] - `calls` [EXTRACTED]
- [[length()_1]] - `calls` [EXTRACTED]
- [[min_of()]] - `calls` [EXTRACTED]
- [[outline()]] - `calls` [EXTRACTED]
- [[primformula.h]] - `contains` [EXTRACTED]
- [[read()_2]] - `calls` [EXTRACTED]
- [[uint32_t_21]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_147