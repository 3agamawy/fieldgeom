---
source_file: "include/fieldgeom/prim/formula.h"
type: "code"
community: "Community 214"
location: "L486"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_214
---

# near_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primformula.h]] · [include/fieldgeom/prim/formula.h:486](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula.h:486)

```cpp
FG_HOT Near near_of(const Step& l, const Point& p) {
  const V q = into(l, p);
  const Foot f = foot(l, q);
  const float e = off_at(l, q);
  const float clear = 2.0F * off_at(l, f.at) + 0.5F * e;
  return {out_of(l, {f.at.x - q.x, f.at.y - q.y, f.at.z - q.z}), out_of(l, times(clear, f.out)), e,
          f.face};
}
```
<!-- context:end -->

## Connections
- [[FG_HOT_1]] - `references` [EXTRACTED]
- [[Point]] - `references` [EXTRACTED]
- [[Step]] - `references` [EXTRACTED]
- [[finish()]] - `calls` [EXTRACTED]
- [[foot()_1]] - `calls` [EXTRACTED]
- [[into()]] - `calls` [EXTRACTED]
- [[off_at()]] - `calls` [EXTRACTED]
- [[out_of()]] - `calls` [EXTRACTED]
- [[primformula.h]] - `contains` [EXTRACTED]
- [[read()_2]] - `calls` [EXTRACTED]
- [[rim_look()]] - `calls` [EXTRACTED]
- [[times()_3]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_214