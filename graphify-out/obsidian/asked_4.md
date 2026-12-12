---
source_file: "include/fieldgeom/view/cells.h"
type: "code"
community: "Community 246"
location: "L58"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_246
---

# asked

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cells.h]] · [include/fieldgeom/view/cells.h:58](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/view/cells.h:58)

```cpp
  std::vector<Cell> cells;         // sorted. The surface passes through no cell that is not here
  std::vector<std::uint8_t> open;  // one per cell. 1: the field has no bound there
  std::uint64_t asked = 0;         // points the field was asked about
```
<!-- context:end -->

## Connections
- [[SurfaceCells]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_246