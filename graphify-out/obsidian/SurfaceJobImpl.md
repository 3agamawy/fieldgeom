---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 159"
location: "L247"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_159
---

# SurfaceJob::Impl

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::SurfaceJob::Impl` · in [[engine.cpp]] · [src/api/engine.cpp:247](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:247)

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
    const Chosen chosen(keeper.get(), scene->program, threads, use);
    mesh::Surface out = mesh::extract(*scene->program, *chosen.evaluator, options, *this);
    if (cancelled()) return JobState::Cancelled;
    chosen.report(use);
    surface = std::move(out);
    return JobState::Succeeded;
  }
};
```
<!-- context:end -->

## Connections
- [[dot-run()_6]] - `method` [EXTRACTED]
- [[Core]] - `inherits` [EXTRACTED]
- [[GpuKeeper_2]] - `references` [EXTRACTED]
- [[GpuUse]] - `references` [EXTRACTED]
- [[Scene_6]] - `references` [EXTRACTED]
- [[Surface_10]] - `references` [EXTRACTED]
- [[SurfaceOptions]] - `references` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[keeper_1]] - `defines` [EXTRACTED]
- [[options_2]] - `defines` [EXTRACTED]
- [[scene_9]] - `defines` [EXTRACTED]
- [[shared_ptr_10]] - `references` [EXTRACTED]
- [[surface_11]] - `defines` [EXTRACTED]
- [[threads_1]] - `defines` [EXTRACTED]
- [[use_3]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_159