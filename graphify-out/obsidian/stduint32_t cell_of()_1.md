---
source_file: "include/fieldgeom/prim/formula.h"
type: "code"
community: "Community 163"
location: "L779"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_163
---

# std::uint32_t cell_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::prim::formula::std::uint32_t cell_of` · in [[primformula.h]] · [include/fieldgeom/prim/formula.h:779](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula.h:779)

```cpp
// The cell of the map that a point is in, or kMapCells.
FG_HOT std::uint32_t cell_of(const View& v, const Point& p) {
  const std::uint32_t x = cell_on(p.hi.x, v.cell[0]);
  const std::uint32_t y = cell_on(p.hi.y, v.cell[1]);
  const std::uint32_t z = cell_on(p.hi.z, v.cell[2]);
  return x < kMapSide && y < kMapSide && z < kMapSide ? (z * kMapSide + y) * kMapSide + x
                                                      : kMapCells;
}
```
<!-- context:end -->

## Connections
- [[FG_HOT_1]] - `references` [EXTRACTED]
- [[Point]] - `references` [EXTRACTED]
- [[View_1]] - `references` [EXTRACTED]
- [[primformula.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_163