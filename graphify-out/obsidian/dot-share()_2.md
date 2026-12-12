---
source_file: "include/fieldgeom/dfm/dfm.h"
type: "code"
community: "Community 399"
location: "L160"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_399
---

# .share()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::dfm::FaceReach::share` · in [[dfm.h]] · [include/fieldgeom/dfm/dfm.h:160](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/dfm/dfm.h:160)

```cpp
  double share() const {
    return points == 0 ? 0.0 : static_cast<double>(reached) / static_cast<double>(points);
  }
```
<!-- context:end -->

## Connections
- [[FaceReach]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_399