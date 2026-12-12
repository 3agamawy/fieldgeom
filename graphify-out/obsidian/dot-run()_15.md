---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 54"
location: "L535"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_54
---

# .run()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::WitnessJob::Impl::run` · in [[engine.cpp]] · [src/api/engine.cpp:535](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:535)

```cpp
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
```
<!-- context:end -->

## Connections
- [[dot-cancelled()_5]] - `calls` [EXTRACTED]
- [[JobState]] - `references` [EXTRACTED]
- [[WitnessJobImpl]] - `method` [EXTRACTED]
- [[asked_of()]] - `calls` [EXTRACTED]
- [[seconds_since()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_54