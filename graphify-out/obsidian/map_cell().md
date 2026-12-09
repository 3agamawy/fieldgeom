---
source_file: "include/fieldgeom/prim/formula.h"
type: "code"
community: "Community 211"
location: "L786"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_211
---

# map_cell()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primformula.h]] · [include/fieldgeom/prim/formula.h:786](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula.h:786)

```cpp
FG_HOT Active map_cell(const View& v, std::uint32_t i) {
  float mid[3];
  float half[3];
  for (int k = 0; k < 3; ++k) {
    const std::uint32_t at = i % kMapSide;
    i /= kMapSide;
    const std::uint32_t from = at < 8U ? 7U - at : at - 8U;
    half[k] = 0.5F * (map_end(from + 1U) - map_end(from)) * v.cell[k];
    mid[k] = (at < 8U ? -0.5F : 0.5F) * (map_end(from + 1U) + map_end(from)) * v.cell[k];
  }
  const Point p{{mid[0], mid[1], mid[2]}, {0.0F, 0.0F, 0.0F}};
  Plain value{};
  return active_in(v, p, 1.0001F * length({half[0], half[1], half[2]}), all_steps(v), value);
}
```
<!-- context:end -->

## Connections
- [[dot-Quick()]] - `calls` [INFERRED]
- [[FG_HOT_1]] - `references` [EXTRACTED]
- [[View_1]] - `references` [EXTRACTED]
- [[active_in()]] - `calls` [EXTRACTED]
- [[all_steps()]] - `calls` [EXTRACTED]
- [[length()_1]] - `calls` [EXTRACTED]
- [[map_designs()]] - `calls` [INFERRED]
- [[map_end()]] - `calls` [EXTRACTED]
- [[primformula.h]] - `contains` [EXTRACTED]
- [[uint32_t_38]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_211