---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 54"
location: "L475"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_54
---

# .run()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::DirectJob::Impl::run` · in [[engine.cpp]] · [src/api/engine.cpp:475](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:475)

```cpp
  JobState run() {
    if (scene == nullptr || scene->program == nullptr) {
      failure = scene == nullptr ? "there is no scene to look at" : "the scene has no field";
      return JobState::Failed;
    }
    if (!view::valid(request.camera)) {
      failure = "the camera describes no picture";
      return JobState::Failed;
    }
    const Asked asked = asked_of(*scene);
    const Chosen chosen(keeper.get(), kNoCard, scene, asked.way, threads, use);
    occupancy = request.occupancy;
    if (occupancy == nullptr) {
      const auto start = std::chrono::steady_clock::now();
      report("coarse cells", 0.0);
      view::CellOptions coarse;
      coarse.size = view::cell_size(*asked.program, {}) * 4.0;
      coarse.within_mm = request.options.within_mm;
      const view::SurfaceCells cells =
          view::surface_cells(*asked.program, *chosen.evaluator, coarse, *this);
      if (cancelled()) return JobState::Cancelled;
      if (cells.cells.empty()) {
        failure = cells.note.empty() ? "the field has no surface" : cells.note;
        return JobState::Failed;
      }
      occupancy = std::make_shared<const view::Occupancy>(view::occupancy(cells));
      seconds_cells = seconds_since(start);
    }
    const auto start = std::chrono::steady_clock::now();
    report("rays", 0.2);
    view = view::direct_view(*asked.program, *chosen.evaluator, *occupancy, request.camera,
                             request.options, *this);
    seconds_rays = seconds_since(start);
    chosen.report(use);
    if (!cancelled()) return JobState::Succeeded;
    view = {};
    return JobState::Cancelled;
  }
```
<!-- context:end -->

## Connections
- [[dot-cancelled()_5]] - `calls` [EXTRACTED]
- [[dot-report()_8]] - `calls` [EXTRACTED]
- [[DirectJobImpl]] - `method` [EXTRACTED]
- [[JobState]] - `references` [EXTRACTED]
- [[asked_of()]] - `calls` [EXTRACTED]
- [[occupancy_3]] - `calls` [EXTRACTED]
- [[seconds_since()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_54