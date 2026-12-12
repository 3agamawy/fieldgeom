---
source_file: "include/fieldgeom/brep/brick_parts.h"
type: "code"
community: "Community 11"
location: "L399"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_11
---

# .start()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::Corners::start` · in [[brick_parts.h]] · [include/fieldgeom/brep/brick_parts.h:399](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_parts.h:399)

```cpp
  FG_HD void start(const P<R>& c, const P<R>& a, const P<R>& b, const P<R>& d) {
    for (int k = 0; k < 8; ++k) {
      const P<R> e = (k & 1) != 0 ? c + a : c - a;
      const P<R> f = (k & 2) != 0 ? e + b : e - b;
      at[k] = (k & 4) != 0 ? f + d : f - d;
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-start()_2]] - `calls` [EXTRACTED]
- [[Corners_1]] - `method` [EXTRACTED]
- [[FG_HD]] - `references` [EXTRACTED]
- [[P]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_11