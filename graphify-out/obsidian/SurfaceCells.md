---
source_file: "include/fieldgeom/view/cells.h"
type: "code"
community: "Community 246"
location: "L53"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_246
---

# SurfaceCells

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::view::SurfaceCells` · in [[cells.h]] · [include/fieldgeom/view/cells.h:53](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/view/cells.h:53)

```cpp
struct SurfaceCells {
  double size = 0.0;               // the side of a cell, mm
  std::uint32_t levels = 0;        // the search started from cells 2^levels cells wide
  std::vector<Cell> cells;         // sorted. The surface passes through no cell that is not here
  std::vector<std::uint8_t> open;  // one per cell. 1: the field has no bound there
  std::uint64_t asked = 0;         // points the field was asked about
  bool limited = false;            // more than CellOptions::most: there is no grid
  std::string note;                // no grid: why

  Vec3 middle(const Cell& c) const {
    return {(c.i + 0.5) * size, (c.j + 0.5) * size, (c.k + 0.5) * size};
  }
  Box3 box(const Cell& c) const {
    return {{c.i * size, c.j * size, c.k * size},
            {(c.i + 1) * size, (c.j + 1) * size, (c.k + 1) * size}};
  }
  double half_diagonal() const;  // from the middle of a cell to a corner
};
```
<!-- context:end -->

## Connections
- [[dot-box()_5]] - `method` [EXTRACTED]
- [[dot-half_diagonal()]] - `method` [EXTRACTED]
- [[dot-middle()_2]] - `method` [EXTRACTED]
- [[Cell_1]] - `references` [EXTRACTED]
- [[SurfaceCellshalf_diagonal()]] - `method` [EXTRACTED]
- [[TEST()_10]] - `references` [INFERRED]
- [[WitnessCache]] - `references` [EXTRACTED]
- [[asked_4]] - `defines` [EXTRACTED]
- [[cells_4]] - `defines` [EXTRACTED]
- [[cells.h]] - `contains` [EXTRACTED]
- [[levels_1]] - `defines` [EXTRACTED]
- [[limited_1]] - `defines` [EXTRACTED]
- [[make()]] - `references` [EXTRACTED]
- [[note_3]] - `defines` [EXTRACTED]
- [[occupancy()]] - `references` [EXTRACTED]
- [[open_6]] - `defines` [EXTRACTED]
- [[refill()]] - `references` [EXTRACTED]
- [[size_7]] - `defines` [EXTRACTED]
- [[string_67]] - `references` [EXTRACTED]
- [[surface_cells()]] - `references` [EXTRACTED]
- [[uint32_t_48]] - `references` [EXTRACTED]
- [[uint64_t_30]] - `references` [EXTRACTED]
- [[uint8_t_10]] - `references` [EXTRACTED]
- [[vector_77]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_246