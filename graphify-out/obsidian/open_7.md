---
source_file: "include/fieldgeom/view/cells.h"
type: "code"
community: "Community 246"
location: "L57"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_246
---

# open

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cells.h]] · [include/fieldgeom/view/cells.h:57](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/view/cells.h:57)

```cpp
  std::uint32_t levels = 0;        // the search started from cells 2^levels cells wide
  std::vector<Cell> cells;         // sorted. The surface passes through no cell that is not here
  std::vector<std::uint8_t> open;  // one per cell. 1: the field has no bound there
```
<!-- context:end -->

## Connections
- [[SurfaceCells]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_246