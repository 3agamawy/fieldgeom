---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 222"
location: "L206"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_222
---

# SurfaceJob::Impl

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::SurfaceJob::Impl` · in [[engine.cpp]] · [src/api/engine.cpp:206](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:206)

```cpp
// ------------------------------------------------------------------------------ surface
struct SurfaceJob::Impl final : Job::Core {
  std::shared_ptr<const Scene> scene;
  mesh::SurfaceOptions options;
  unsigned threads = 1;
  mesh::Surface surface;

  JobState run() {
    if (scene == nullptr || scene->program == nullptr) {
      failure = scene == nullptr ? "there is no scene to draw" : "the scene has no field to draw";
      return JobState::Failed;
    }
    const std::unique_ptr<eval::Evaluator> evaluator =
        eval::make_reference_evaluator(scene->program, threads);
    mesh::Surface out = mesh::extract(*scene->program, *evaluator, options, *this);
    if (cancelled()) return JobState::Cancelled;
    surface = std::move(out);
    return JobState::Succeeded;
  }
};
```
<!-- context:end -->

## Connections
- [[dot-run()_6]] - `method` [EXTRACTED]
- [[Core]] - `inherits` [EXTRACTED]
- [[Scene_6]] - `references` [EXTRACTED]
- [[Surface_10]] - `references` [EXTRACTED]
- [[SurfaceOptions]] - `references` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[options_3]] - `defines` [EXTRACTED]
- [[scene_12]] - `defines` [EXTRACTED]
- [[shared_ptr_8]] - `references` [EXTRACTED]
- [[surface_11]] - `defines` [EXTRACTED]
- [[threads_2]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_222