---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Community 295"
location: "L208"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_295
---

# DirectRequest

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::DirectRequest` · in [[engine.h]] · [include/fieldgeom/api/engine.h:208](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h:208)

```cpp
// Plan A: one picture from one camera.
struct DirectRequest {
  view::Camera camera;
  view::DirectOptions options;
  // The coarse cells of the same scene, from an earlier picture of it (DirectJob::occupancy):
  // a turn of the camera does not make them again. Null: they are made first.
  std::shared_ptr<const view::Occupancy> occupancy;
};
```
<!-- context:end -->

## Connections
- [[Camera_5]] - `references` [EXTRACTED]
- [[DirectJobImpl]] - `references` [EXTRACTED]
- [[DirectOptions]] - `references` [EXTRACTED]
- [[Engineview_direct()]] - `references` [EXTRACTED]
- [[Occupancy]] - `references` [EXTRACTED]
- [[camera_4]] - `defines` [EXTRACTED]
- [[engine.h]] - `contains` [EXTRACTED]
- [[occupancy_2]] - `defines` [EXTRACTED]
- [[options_4]] - `defines` [EXTRACTED]
- [[shared_ptr_23]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_295