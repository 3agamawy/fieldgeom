---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Community 314"
location: "L346"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_314
---

# .view_direct()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Engine::view_direct` · in [[engine.h]] · [include/fieldgeom/api/engine.h:346](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h:346)

```cpp
  // The other two ways to a picture (SurfacePath). Each starts and returns at once, and asks the
  // same field as surface() does, on the GPU when options.within_mm allows it.
  std::unique_ptr<DirectJob> view_direct(std::shared_ptr<const Scene> scene, DirectRequest request);
```
<!-- context:end -->

## Connections
- [[8. Three surface paths side by side today's triangles, Plan A and Plan B]] - `references` [INFERRED]
- [[8. Three ways to form the surface, side by side_1]] - `references` [INFERRED]
- [[Engine_1]] - `method` [EXTRACTED]

#graphify/code #graphify/INFERRED #community/Community_314