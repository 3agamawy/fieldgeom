---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Community 295"
location: "L213"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_295
---

# occupancy

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[engine.h]] · [include/fieldgeom/api/engine.h:213](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h:213)

```cpp
  // The coarse cells of the same scene, from an earlier picture of it (DirectJob::occupancy):
  // a turn of the camera does not make them again. Null: they are made first.
  std::shared_ptr<const view::Occupancy> occupancy;
```
<!-- context:end -->

## Connections
- [[DirectRequest]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_295