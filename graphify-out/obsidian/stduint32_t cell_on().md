---
source_file: "include/fieldgeom/prim/formula.h"
type: "code"
community: "Community 163"
location: "L769"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_163
---

# std::uint32_t cell_on()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::prim::formula::std::uint32_t cell_on` · in [[primformula.h]] · [include/fieldgeom/prim/formula.h:769](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula.h:769)

```cpp
// kMapSide: beyond all of them.
FG_HOT std::uint32_t cell_on(float x, float cell) {
  const float t = abs_of(x) / cell;
  if (!(t < 25.0F)) {
    return kMapSide;
  }
  const std::uint32_t k =
      t < 5.0F ? static_cast<std::uint32_t>(t) : (t < 7.0F ? 5U : (t < 12.0F ? 6U : 7U));
  return x < 0.0F ? 7U - k : 8U + k;
}
```
<!-- context:end -->

## Connections
- [[FG_HOT_1]] - `references` [EXTRACTED]
- [[abs_of()]] - `calls` [EXTRACTED]
- [[primformula.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_163