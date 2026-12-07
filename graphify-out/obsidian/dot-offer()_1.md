---
source_file: "include/fieldgeom/brep/brick_parts.h"
type: "code"
community: "Community 11"
location: "L139"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_11
---

# .offer()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::Anchors::offer` · in [[brick_parts.h]] · [include/fieldgeom/brep/brick_parts.h:139](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_parts.h:139)

```cpp
  FG_HD void offer(R distance, const P<R>& point, R error, R same) {
    for (int i = 0; i < count; ++i) {
      const P<R> d = x[i] - point;
      if (dot(d, d) < same * same) {
        return;
      }
    }
    if (count == kMost) {
      if (!(distance < far[kMost - 1])) {
        return;
      }
      --count;
    }
    int i = count++;
    for (; i > 0 && far[i - 1] > distance; --i) {
      x[i] = x[i - 1];
      far[i] = far[i - 1];
      err[i] = err[i - 1];
    }
    x[i] = point;
    far[i] = distance;
    err[i] = error;
  }
```
<!-- context:end -->

## Connections
- [[dot-offer()_1]] - `calls` [EXTRACTED]
- [[Anchors]] - `method` [EXTRACTED]
- [[FG_HD_1]] - `references` [EXTRACTED]
- [[P]] - `references` [EXTRACTED]
- [[dot()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_11