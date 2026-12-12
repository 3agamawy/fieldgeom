---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Community 88"
location: "L223"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_88
---

# .gpu()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::DirectJob::gpu` · in [[engine.h]] · [include/fieldgeom/api/engine.h:223](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h:223)

```cpp
  double seconds_cells() const;  // after wait(): making the coarse cells. 0 when they were given
  double seconds_rays() const;   // after wait(): the rays
  const GpuUse& gpu() const;     // after wait()
```
<!-- context:end -->

## Connections
- [[DirectJob]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_88