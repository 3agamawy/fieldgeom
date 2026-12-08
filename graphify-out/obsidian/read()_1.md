---
source_file: "include/fieldgeom/prim/formula.h"
type: "code"
community: "Community 218"
location: "L427"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_218
---

# read()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primformula.h]] · [include/fieldgeom/prim/formula.h:427](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula.h:427)

```cpp
FG_HD void read(Slot& out, const Step& l, std::uint32_t step, const Point& p) {
  const V q = into(l, p);
  const float d = l.flip != 0U ? -distance(l, q) : distance(l, q);
  const float e = off_at(l, q);
  out = {d - e, d + e, kLower | kUpper, step};
}
```
<!-- context:end -->

## Connections
- [[FG_HD_2]] - `references` [EXTRACTED]
- [[Hint]] - `references` [EXTRACTED]
- [[Point]] - `references` [EXTRACTED]
- [[Slot]] - `references` [EXTRACTED]
- [[Step]] - `references` [EXTRACTED]
- [[beside()]] - `calls` [EXTRACTED]
- [[distance()]] - `calls` [EXTRACTED]
- [[foot()_2]] - `calls` [EXTRACTED]
- [[into()]] - `calls` [EXTRACTED]
- [[longest()]] - `calls` [EXTRACTED]
- [[near_of()_1]] - `calls` [EXTRACTED]
- [[off_at()]] - `calls` [EXTRACTED]
- [[out_of()]] - `calls` [EXTRACTED]
- [[primformula.h]] - `contains` [EXTRACTED]
- [[run()_2]] - `calls` [EXTRACTED]
- [[uint32_t_26]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_218