---
source_file: "include/fieldgeom/view/cells.h"
type: "code"
community: "Community 246"
location: "L65"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_246
---

# .box()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::view::SurfaceCells::box` · in [[cells.h]] · [include/fieldgeom/view/cells.h:65](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/view/cells.h:65)

```cpp
  Box3 box(const Cell& c) const {
    return {{c.i * size, c.j * size, c.k * size},
            {(c.i + 1) * size, (c.j + 1) * size, (c.k + 1) * size}};
  }
```
<!-- context:end -->

## Connections
- [[Box3]] - `references` [EXTRACTED]
- [[Cell_1]] - `references` [EXTRACTED]
- [[SurfaceCells]] - `method` [EXTRACTED]
- [[refill()]] - `calls` [INFERRED]
- [[refill()_1]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_246