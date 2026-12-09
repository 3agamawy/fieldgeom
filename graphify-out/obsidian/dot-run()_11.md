---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 249"
location: "L328"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_249
---

# .run()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::SurfaceJob::Impl::run` · in [[engine.cpp]] · [src/api/engine.cpp:328](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:328)

```cpp
  JobState run() {
    if (scene == nullptr || scene->program == nullptr) {
      failure = scene == nullptr ? "there is no scene to draw" : "the scene has no field to draw";
      return JobState::Failed;
    }
    if (scene->faces == nullptr || simple(*scene->program)) {
      draw(Way::Formula, *scene->program);
      const bool good = surface.suspect == 0 && surface.open == 0 && !surface.triangles.empty();
      if (cancelled() || good || scene->field() == scene->program) return end();
    }
    draw(Way::Faces, *scene->field());
    return end();
  }
```
<!-- context:end -->

## Connections
- [[dot-cancelled()_5]] - `calls` [EXTRACTED]
- [[dot-draw()]] - `calls` [EXTRACTED]
- [[dot-end()]] - `calls` [EXTRACTED]
- [[dot-field()_1]] - `calls` [INFERRED]
- [[dot-simple()]] - `calls` [EXTRACTED]
- [[JobState]] - `references` [EXTRACTED]
- [[SurfaceJobImpl]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_249