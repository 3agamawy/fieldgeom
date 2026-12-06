---
source_file: "src/api/engine.cpp"
type: "code"
community: "Product Readiness and Identity"
location: "L166"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# EvalJob::Impl

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::EvalJob::Impl` · in [[engine.cpp]] · [src/api/engine.cpp:166](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:166)

```cpp
// ----------------------------------------------------------------------------- evaluate
struct EvalJob::Impl final : Job::Core {
  std::shared_ptr<const Scene> scene;
  std::vector<Vec3> points;
  eval::EvalOptions options;
  unsigned threads = 1;
  std::vector<eval::Sample> samples;

  JobState run() {
    if (scene == nullptr) {
      failure = "there is no scene to evaluate";
      return JobState::Failed;
    }
    if (scene->program == nullptr) {
      failure = "the scene has no field to evaluate";
      return JobState::Failed;
    }
    const std::unique_ptr<eval::Evaluator> evaluator =
        eval::make_reference_evaluator(scene->program, threads);
    // In pieces, so that the job can be cancelled and can say how far it is.
    const std::size_t piece = std::size_t{1024} * threads;
    std::vector<eval::Sample> out(points.size());
    for (std::size_t at = 0; at < points.size(); at += piece) {
      if (cancelled()) return JobState::Cancelled;
      const std::size_t n = std::min(piece, points.size() - at);
      evaluator->eval(std::span<const Vec3>(points).subspan(at, n), options,
                      std::span<eval::Sample>(out).subspan(at, n));
      report("evaluating", static_cast<double>(at + n) / static_cast<double>(points.size()));
    }
    samples = std::move(out);
    return JobState::Succeeded;
  }
};
```
<!-- context:end -->

## Connections
- [[dot-run()_4]] - `method` [EXTRACTED]
- [[Core]] - `inherits` [EXTRACTED]
- [[EvalOptions]] - `references` [EXTRACTED]
- [[Sample_11]] - `references` [EXTRACTED]
- [[Scene_2]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[options_1]] - `defines` [EXTRACTED]
- [[points_2]] - `defines` [EXTRACTED]
- [[samples_3]] - `defines` [EXTRACTED]
- [[scene_3]] - `defines` [EXTRACTED]
- [[shared_ptr_3]] - `references` [EXTRACTED]
- [[threads]] - `defines` [EXTRACTED]
- [[vector_14]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Product_Readiness_and_Identity