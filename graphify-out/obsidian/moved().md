---
source_file: "include/fieldgeom/prim/formula.h"
type: "code"
community: "Community 163"
location: "L165"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_163
---

# moved()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primformula.h]] · [include/fieldgeom/prim/formula.h:165](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula.h:165)

```cpp
FG_HOT Point moved(const Point& p, V d) {
  Point q;
  float rest = 0.0F;
  q.hi.x = exact_sum(p.hi.x, d.x, rest);
  q.lo.x = p.lo.x + rest;
  q.hi.y = exact_sum(p.hi.y, d.y, rest);
  q.lo.y = p.lo.y + rest;
  q.hi.z = exact_sum(p.hi.z, d.z, rest);
  q.lo.z = p.lo.z + rest;
  return q;
}
```
<!-- context:end -->

## Connections
- [[FG_HOT_1]] - `references` [EXTRACTED]
- [[Point]] - `references` [EXTRACTED]
- [[V]] - `references` [EXTRACTED]
- [[close_look()]] - `calls` [EXTRACTED]
- [[exact_sum()]] - `calls` [EXTRACTED]
- [[finish()]] - `calls` [EXTRACTED]
- [[primformula.h]] - `contains` [EXTRACTED]
- [[rim_look()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_163