---
source_file: "include/fieldgeom/view/cells.h"
type: "code"
community: "Community 246"
location: "L56"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_246
---

# cells

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cells.h]] · [include/fieldgeom/view/cells.h:56](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/view/cells.h:56)

```cpp
  double size = 0.0;               // the side of a cell, mm
  std::uint32_t levels = 0;        // the search started from cells 2^levels cells wide
  std::vector<Cell> cells;         // sorted. The surface passes through no cell that is not here
```
<!-- context:end -->

## Connections
- [[SurfaceCells]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_246