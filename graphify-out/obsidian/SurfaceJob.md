---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Community 109"
location: "L128"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_109
---

# SurfaceJob

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::SurfaceJob` · in [[engine.h]] · [include/fieldgeom/api/engine.h:128](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h:128)

```cpp
// Drawing the surface of a scene as triangles, for display only.
class SurfaceJob final : public Job {
 public:
  // After wait(): the surface. Empty unless the job succeeded. One without triangles says why.
  const mesh::Surface& surface() const;
  const GpuUse& gpu() const;  // after wait()

 private:
  friend class Engine;
  struct Impl;
  explicit SurfaceJob(std::unique_ptr<Impl> impl);
};
```
<!-- context:end -->

## Connections
- [[dot-gpu()_1]] - `method` [EXTRACTED]
- [[dot-surface()_1]] - `method` [EXTRACTED]
- [[Enginesurface()]] - `references` [EXTRACTED]
- [[Job]] - `inherits` [EXTRACTED]
- [[SurfaceJobgpu()]] - `method` [EXTRACTED]
- [[SurfaceJobsurface()]] - `method` [EXTRACTED]
- [[Work]] - `references` [EXTRACTED]
- [[engine.h]] - `contains` [EXTRACTED]
- [[view()]] - `references` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_109