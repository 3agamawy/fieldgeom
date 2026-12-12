---
source_file: "include/fieldgeom/api/engine.h"
type: "code"
community: "Community 88"
location: "L181"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_88
---

# SurfaceJob

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::SurfaceJob` · in [[engine.h]] · [include/fieldgeom/api/engine.h:181](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/api/engine.h:181)

```cpp
// Drawing the surface of a scene as triangles, for display only.
class SurfaceJob final : public Job {
 public:
  // After wait(): the surface. Empty unless the job succeeded. One without triangles says why.
  const mesh::Surface& surface() const;
  const GpuUse& gpu() const;  // after wait()
  // While it runs: the latest picture of a round (mesh::SurfaceOptions::on_round), to be shown
  // early. Null before the first and once the drawing is over. `number` counts the pictures so far.
  std::shared_ptr<const mesh::Surface> picture(std::uint64_t* number = nullptr) const;

 private:
  friend class Engine;
  struct Impl;
  explicit SurfaceJob(std::unique_ptr<Impl> impl);
};
```
<!-- context:end -->

## Connections
- [[dot-gpu()_3]] - `method` [EXTRACTED]
- [[dot-picture()]] - `method` [EXTRACTED]
- [[dot-surface()_1]] - `method` [EXTRACTED]
- [[Enginesurface()]] - `references` [EXTRACTED]
- [[Job]] - `inherits` [EXTRACTED]
- [[Mesh]] - `references` [EXTRACTED]
- [[SurfaceJobgpu()]] - `method` [EXTRACTED]
- [[SurfaceJobpicture()]] - `method` [EXTRACTED]
- [[SurfaceJobsurface()]] - `method` [EXTRACTED]
- [[Work]] - `references` [EXTRACTED]
- [[engine.h]] - `contains` [EXTRACTED]
- [[view()]] - `references` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_88