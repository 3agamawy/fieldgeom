---
source_file: "include/fieldgeom/view/cells.h"
type: "code"
community: "Community 246"
location: "L50"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_246
---

# levels

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cells.h]] · [include/fieldgeom/view/cells.h:50](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/view/cells.h:50)

```cpp
  // The coarsest cells the search starts from are 2^levels cells wide. 0: as many as the shape's
  // box needs. A field that only gives bounds can clear a cell at one width and not at another,
  // so two grids are compared only when they were made with the same number.
  std::uint32_t levels = 0;
```
<!-- context:end -->

## Connections
- [[CellOptions]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_246