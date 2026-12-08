---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 159"
location: "L283"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_159
---

# SurfaceJob::Impl

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::SurfaceJob::Impl` · in [[engine.cpp]] · [src/api/engine.cpp:283](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:283)

```cpp
// ------------------------------------------------------------------------------ surface
struct SurfaceJob::Impl final : Job::Core {
  std::shared_ptr<const Scene> scene;
  mesh::SurfaceOptions options;
  unsigned threads = 1;
  mesh::Surface surface;
  std::shared_ptr<GpuKeeper> keeper;
  GpuUse use;

  JobState run() {
    if (scene == nullptr || scene->program == nullptr) {
      failure = scene == nullptr ? "there is no scene to draw" : "the scene has no field to draw";
      return JobState::Failed;
    }
    const Chosen chosen(keeper.get(), *scene, true, threads, use);
    mesh::Surface out = mesh::extract(*scene->field(), *chosen.evaluator, options, *this);
    if (cancelled()) return JobState::Cancelled;
    chosen.report(use);
    surface = std::move(out);
    return JobState::Succeeded;
  }
};
```
<!-- context:end -->

## Connections
- [[dot-run()_7]] - `method` [EXTRACTED]
- [[Core]] - `inherits` [EXTRACTED]
- [[GpuKeeper_2]] - `references` [EXTRACTED]
- [[GpuUse]] - `references` [EXTRACTED]
- [[Scene_16]] - `references` [EXTRACTED]
- [[Surface_7]] - `references` [EXTRACTED]
- [[SurfaceOptions]] - `references` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[keeper_1]] - `defines` [EXTRACTED]
- [[options_3]] - `defines` [EXTRACTED]
- [[scene_5]] - `defines` [EXTRACTED]
- [[shared_ptr_26]] - `references` [EXTRACTED]
- [[surface_8]] - `defines` [EXTRACTED]
- [[threads_1]] - `defines` [EXTRACTED]
- [[use_4]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_159