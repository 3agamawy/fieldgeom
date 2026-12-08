---
source_file: "include/fieldgeom/brep/brick_parts.h"
type: "code"
community: "Community 120"
location: "L409"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_120
---

# .measure()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::Corners::measure` · in [[brick_parts.h]] · [include/fieldgeom/brep/brick_parts.h:409](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_parts.h:409)

```cpp
  FG_HD void measure(const Anchors<R>& from) {
    anchors = from.count;
    for (int i = 0; i < anchors; ++i) {
      for (int k = 0; k < 8; ++k) {
        upper[i][k] = norm(at[k] - from.x[i]) + from.err[i];
      }
    }
  }
```
<!-- context:end -->

## Connections
- [[Anchors]] - `references` [EXTRACTED]
- [[Corners]] - `method` [EXTRACTED]
- [[FG_HD]] - `references` [EXTRACTED]
- [[norm()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_120