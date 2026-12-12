---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 99"
location: "L464"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_99
---

# DirectJob::Impl

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::DirectJob::Impl` · in [[engine.cpp]] · [src/api/engine.cpp:464](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:464)

```cpp
struct DirectJob::Impl final : Job::Core {
  std::shared_ptr<const Scene> scene;
  DirectRequest request;
  unsigned threads = 1;
  std::shared_ptr<GpuKeeper> keeper;
  view::DirectView view;
  std::shared_ptr<const view::Occupancy> occupancy;
  double seconds_cells = 0.0;
  double seconds_rays = 0.0;
  GpuUse use;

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
};
```
<!-- context:end -->

## Connections
- [[dot-run()_10]] - `method` [EXTRACTED]
- [[Core_1]] - `inherits` [EXTRACTED]
- [[DirectRequest]] - `references` [EXTRACTED]
- [[DirectView]] - `references` [EXTRACTED]
- [[GpuKeeper_2]] - `references` [EXTRACTED]
- [[GpuUse_7]] - `references` [EXTRACTED]
- [[Occupancy]] - `references` [EXTRACTED]
- [[Scene_40]] - `references` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[keeper_2]] - `defines` [EXTRACTED]
- [[occupancy_3]] - `defines` [EXTRACTED]
- [[request_4]] - `defines` [EXTRACTED]
- [[scene_43]] - `defines` [EXTRACTED]
- [[seconds_cells]] - `defines` [EXTRACTED]
- [[seconds_rays]] - `defines` [EXTRACTED]
- [[shared_ptr_52]] - `references` [EXTRACTED]
- [[threads_10]] - `defines` [EXTRACTED]
- [[use_7]] - `defines` [EXTRACTED]
- [[view_19]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_99