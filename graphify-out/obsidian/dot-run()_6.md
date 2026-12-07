---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 222"
location: "L212"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_222
---

# .run()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::SurfaceJob::Impl::run` · in [[engine.cpp]] · [src/api/engine.cpp:212](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:212)

```cpp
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
```
<!-- context:end -->

## Connections
- [[dot-cancelled()_4]] - `calls` [EXTRACTED]
- [[JobState]] - `references` [EXTRACTED]
- [[SurfaceJobImpl]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_222