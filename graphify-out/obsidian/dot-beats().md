---
source_file: "include/fieldgeom/brep/brick_parts.h"
type: "code"
community: "Community 11"
location: "L417"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_11
---

# .beats()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::Corners::beats` · in [[brick_parts.h]] · [include/fieldgeom/brep/brick_parts.h:417](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_parts.h:417)

```cpp
  FG_HD bool beats(const R (&lower)[8], R pad) const {
    for (int i = 0; i < anchors; ++i) {
      bool all = true;
      for (int k = 0; k < 8 && all; ++k) {
        all = lower[k] > upper[i][k] + pad;
      }
      if (all) {
        return true;
      }
    }
    return false;
  }
```
<!-- context:end -->

## Connections
- [[dot-beats()]] - `calls` [EXTRACTED]
- [[dot-beats_box()]] - `calls` [EXTRACTED]
- [[dot-beats_ring()]] - `calls` [EXTRACTED]
- [[Corners]] - `method` [EXTRACTED]
- [[CurveT]] - `references` [EXTRACTED]
- [[FG_HD]] - `references` [EXTRACTED]
- [[FaceT]] - `references` [EXTRACTED]
- [[FootT]] - `references` [EXTRACTED]
- [[P]] - `references` [EXTRACTED]
- [[axial()]] - `calls` [EXTRACTED]
- [[dot()_1]] - `calls` [EXTRACTED]
- [[held()]] - `calls` [EXTRACTED]
- [[length()]] - `calls` [EXTRACTED]
- [[norm()_1]] - `calls` [EXTRACTED]
- [[times()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_11