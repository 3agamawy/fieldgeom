---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 99"
location: "L524"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_99
---

# WitnessJob::Impl

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::WitnessJob::Impl` · in [[engine.cpp]] · [src/api/engine.cpp:524](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:524)

```cpp
struct WitnessJob::Impl final : Job::Core {
  std::shared_ptr<const Scene> scene;
  WitnessRequest request;
  unsigned threads = 1;
  std::shared_ptr<GpuKeeper> keeper;
  std::shared_ptr<const view::WitnessCache> cache;
  view::Refilled refilled;
  std::vector<Box3> dirty;
  double seconds = 0.0;
  GpuUse use;

  JobState run() {
    if (scene == nullptr || scene->program == nullptr) {
      failure = scene == nullptr ? "there is no scene to look at" : "the scene has no field";
      return JobState::Failed;
    }
    const auto start = std::chrono::steady_clock::now();
    const Asked asked = asked_of(*scene);
    const Chosen chosen(keeper.get(), kNoCard, scene, asked.way, threads, use);
    view::WitnessOptions options = request.options;
    const bool refill = request.from != nullptr && request.before != nullptr &&
                        request.before->program != nullptr && !request.from->points.empty();
    if (refill) {
      // Where the two designs differ, with room for the cells that touch the change.
      auto next = std::make_shared<view::WitnessCache>(*request.from);
      options.levels = next->cells.levels;
      options.spacing = next->cells.size;
      options.tolerance = next->tolerance;
      dirty = view::dirty_boxes(*request.before->program, *scene->program,
                                2.0 * next->cells.half_diagonal());
      refilled = view::refill(*next, *asked.program, *chosen.evaluator, dirty, options, *this);
      if (cancelled()) return JobState::Cancelled;
      if (refilled.done) cache = std::move(next);
    }
    if (cache == nullptr) {
      refilled = {};
      auto made = std::make_shared<view::WitnessCache>(
          view::witnesses(*asked.program, *chosen.evaluator, options, *this));
      if (cancelled()) return JobState::Cancelled;
      cache = std::move(made);
    }
    seconds = seconds_since(start);
    chosen.report(use);
    return JobState::Succeeded;
  }
};
```
<!-- context:end -->

## Connections
- [[dot-run()_15]] - `method` [EXTRACTED]
- [[Box3]] - `references` [EXTRACTED]
- [[Core_1]] - `inherits` [EXTRACTED]
- [[GpuKeeper_2]] - `references` [EXTRACTED]
- [[GpuUse_7]] - `references` [EXTRACTED]
- [[Refilled]] - `references` [EXTRACTED]
- [[Scene_40]] - `references` [EXTRACTED]
- [[WitnessCache]] - `references` [EXTRACTED]
- [[WitnessRequest]] - `references` [EXTRACTED]
- [[cache]] - `defines` [EXTRACTED]
- [[dirty]] - `defines` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[keeper_4]] - `defines` [EXTRACTED]
- [[refilled_1]] - `defines` [EXTRACTED]
- [[request_5]] - `defines` [EXTRACTED]
- [[scene_46]] - `defines` [EXTRACTED]
- [[seconds_8]] - `defines` [EXTRACTED]
- [[shared_ptr_57]] - `references` [EXTRACTED]
- [[threads_12]] - `defines` [EXTRACTED]
- [[use_9]] - `defines` [EXTRACTED]
- [[vector_166]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_99