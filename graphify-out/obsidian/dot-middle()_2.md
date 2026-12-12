---
source_file: "include/fieldgeom/view/cells.h"
type: "code"
community: "Community 246"
location: "L62"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_246
---

# .middle()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::view::SurfaceCells::middle` · in [[cells.h]] · [include/fieldgeom/view/cells.h:62](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/view/cells.h:62)

```cpp
  Vec3 middle(const Cell& c) const {
    return {(c.i + 0.5) * size, (c.j + 0.5) * size, (c.k + 0.5) * size};
  }
```
<!-- context:end -->

## Connections
- [[Cell_1]] - `references` [EXTRACTED]
- [[SurfaceCells]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[make()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_246