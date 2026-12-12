---
source_file: "include/fieldgeom/view/cells.h"
type: "code"
community: "Community 246"
location: "L40"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_246
---

# CellOptions

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::view::CellOptions` · in [[cells.h]] · [include/fieldgeom/view/cells.h:40](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/view/cells.h:40)

```cpp
struct CellOptions {
  // The side of a cell, mm. 0: the longest side of the shape's box, divided by 256.
  double size = 0.0;
  // Above 0: the field may be asked with this allowance (eval::EvalOptions::within_mm), which
  // lets an engine with a GPU answer there. The bound it states is used as it is.
  double within_mm = 0.0;
  std::uint64_t most = 4'000'000;  // cells. A grid that would hold more is not made
  // The coarsest cells the search starts from are 2^levels cells wide. 0: as many as the shape's
  // box needs. A field that only gives bounds can clear a cell at one width and not at another,
  // so two grids are compared only when they were made with the same number.
  std::uint32_t levels = 0;
};
```
<!-- context:end -->

## Connections
- [[cell_options()]] - `references` [EXTRACTED]
- [[cell_size()]] - `references` [EXTRACTED]
- [[cells.h]] - `contains` [EXTRACTED]
- [[descend()]] - `references` [EXTRACTED]
- [[levels_1]] - `defines` [EXTRACTED]
- [[most_2]] - `defines` [EXTRACTED]
- [[refill()_1]] - `references` [EXTRACTED]
- [[size_5]] - `defines` [EXTRACTED]
- [[surface_cells()]] - `references` [EXTRACTED]
- [[uint32_t_49]] - `references` [EXTRACTED]
- [[uint64_t_32]] - `references` [EXTRACTED]
- [[within_mm_2]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_246