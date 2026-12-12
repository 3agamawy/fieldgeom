---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 99"
location: "L292"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_99
---

# EvalJob::Impl

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::EvalJob::Impl` · in [[engine.cpp]] · [src/api/engine.cpp:292](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:292)

```cpp
// ----------------------------------------------------------------------------- evaluate
struct EvalJob::Impl final : Job::Core {
  std::shared_ptr<const Scene> scene;
  std::vector<Vec3> points;
  eval::EvalOptions options;
  unsigned threads = 1;
  std::vector<eval::Sample> samples;
  std::shared_ptr<GpuKeeper> keeper;
  GpuUse use;

  JobState run() {
    if (scene == nullptr) {
      failure = "there is no scene to evaluate";
      return JobState::Failed;
    }
    if (scene->program == nullptr) {
      failure = "the scene has no field to evaluate";
      return JobState::Failed;
    }
    // Without a certificate the caller asks for what min and max give by themselves.
    const Way way = options.certify != eval::Certify::None ? Way::Exact : Way::Formula;
    const bool quick = options.within_mm > 0.0;
    const Chosen chosen(quick ? keeper.get() : nullptr, quick ? kNoCard : kExact, scene, way,
                        threads, use);
    const eval::Evaluator* evaluator = chosen.evaluator.get();
    // In pieces, so that the job can be cancelled and can say how far it is.
    const std::size_t piece =
        chosen.card != nullptr ? std::size_t{1} << 21 : std::size_t{1024} * threads;
    std::vector<eval::Sample> out(points.size());
    for (std::size_t at = 0; at < points.size(); at += piece) {
      if (cancelled()) return JobState::Cancelled;
      const std::size_t n = std::min(piece, points.size() - at);
      evaluator->eval(std::span<const Vec3>(points).subspan(at, n), options,
                      std::span<eval::Sample>(out).subspan(at, n));
      report("evaluating", static_cast<double>(at + n) / static_cast<double>(points.size()));
    }
    chosen.report(use);
    samples = std::move(out);
    return JobState::Succeeded;
  }
};
```
<!-- context:end -->

## Connections
- [[dot-run()_11]] - `method` [EXTRACTED]
- [[Core_1]] - `inherits` [EXTRACTED]
- [[EvalOptions]] - `references` [EXTRACTED]
- [[GpuKeeper_2]] - `references` [EXTRACTED]
- [[GpuUse_7]] - `references` [EXTRACTED]
- [[Sample_23]] - `references` [EXTRACTED]
- [[Scene_40]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[keeper_2]] - `defines` [EXTRACTED]
- [[options_6]] - `defines` [EXTRACTED]
- [[points_38]] - `defines` [EXTRACTED]
- [[samples_9]] - `defines` [EXTRACTED]
- [[scene_44]] - `defines` [EXTRACTED]
- [[shared_ptr_57]] - `references` [EXTRACTED]
- [[threads_10]] - `defines` [EXTRACTED]
- [[use_7]] - `defines` [EXTRACTED]
- [[vector_166]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_99