---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 54"
location: "L291"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_54
---

# .run()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::SurfaceJob::Impl::run` · in [[engine.cpp]] · [src/api/engine.cpp:291](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:291)

```cpp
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
```
<!-- context:end -->

## Connections
- [[dot-cancelled()_4]] - `calls` [EXTRACTED]
- [[dot-field()_1]] - `calls` [INFERRED]
- [[JobState]] - `references` [EXTRACTED]
- [[SurfaceJobImpl]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_54