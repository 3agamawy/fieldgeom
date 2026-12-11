---
source_file: "include/fieldgeom/prim/formula.h"
type: "code"
community: "Community 214"
location: "L178"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_214
---

# into()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primformula.h]] · [include/fieldgeom/prim/formula.h:178](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula.h:178)

```cpp
// The point in the leaf's own frame. Near numbers are subtracted, so nothing is lost there.
FG_HOT V into(const Step& l, const Point& p) {
  const V d{(p.hi.x - l.at[0]) + (p.lo.x - l.rest[0]), (p.hi.y - l.at[1]) + (p.lo.y - l.rest[1]),
            (p.hi.z - l.at[2]) + (p.lo.z - l.rest[2])};
  if (l.upright != 0U) {
    return d;
  }
  return {l.turn[0] * d.x + l.turn[1] * d.y + l.turn[2] * d.z,
          l.turn[4] * d.x + l.turn[5] * d.y + l.turn[6] * d.z,
          l.turn[8] * d.x + l.turn[9] * d.y + l.turn[10] * d.z};
}
```
<!-- context:end -->

## Connections
- [[FG_HOT_1]] - `references` [EXTRACTED]
- [[Point]] - `references` [EXTRACTED]
- [[Step]] - `references` [EXTRACTED]
- [[close_look()]] - `calls` [EXTRACTED]
- [[in_space()]] - `calls` [EXTRACTED]
- [[near_of()_1]] - `calls` [EXTRACTED]
- [[primformula.h]] - `contains` [EXTRACTED]
- [[read()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_214