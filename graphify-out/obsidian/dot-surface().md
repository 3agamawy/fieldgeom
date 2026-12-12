---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Community 314"
location: "L341"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_314
---

# .surface()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Engine::surface` · in [[engine.h]] · [include/fieldgeom/api/engine.h:341](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h:341)

```cpp
  // Starts drawing the scene's surface and returns at once. The triangles do not depend on the
  // number of threads. With the graphics card they can differ, within the same tolerance.
  std::unique_ptr<SurfaceJob> surface(std::shared_ptr<const Scene> scene,
                                      const mesh::SurfaceOptions& options = {});
```
<!-- context:end -->

## Connections
- [[8. Three ways to form the surface, side by side_1]] - `references` [INFERRED]
- [[Engine_1]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_314