---
source_file: "include/fieldgeom/view/cells.h"
type: "code"
community: "Community 246"
location: "L59"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_246
---

# limited

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cells.h]] · [include/fieldgeom/view/cells.h:59](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/view/cells.h:59)

```cpp
  std::vector<std::uint8_t> open;  // one per cell. 1: the field has no bound there
  std::uint64_t asked = 0;         // points the field was asked about
  bool limited = false;            // more than CellOptions::most: there is no grid
```
<!-- context:end -->

## Connections
- [[SurfaceCells]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_246