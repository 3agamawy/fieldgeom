---
source_file: "include/fieldgeom/prim/formula.h"
type: "code"
community: "Community 214"
location: "L201"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_214
---

# beyond()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primformula.h]] · [include/fieldgeom/prim/formula.h:201](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula.h:201)

```cpp
// How far x is beyond one end of -k to k, unless that end is open. `face`: the number of the end.
FG_HOT float beyond(const Step& l, float x, float k, std::uint32_t face) {
  return ((l.open >> face) & 1U) != 0U ? -kFar : x - k;
}
```
<!-- context:end -->

## Connections
- [[FG_HOT_1]] - `references` [EXTRACTED]
- [[Step]] - `references` [EXTRACTED]
- [[around_low_end()]] - `calls` [EXTRACTED]
- [[beside()_1]] - `calls` [EXTRACTED]
- [[distance()]] - `calls` [EXTRACTED]
- [[foot()_1]] - `calls` [EXTRACTED]
- [[foot_on()]] - `calls` [INFERRED]
- [[primformula.h]] - `contains` [EXTRACTED]
- [[uint32_t_37]] - `references` [EXTRACTED]
- [[within()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_214