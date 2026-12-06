---
source_file: "src/api/engine.cpp"
type: "code"
community: "Fixture Shell Emission"
location: "L173"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Shell_Emission
---

# .run()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::EvalJob::Impl::run` · in [[engine.cpp]] · [src/api/engine.cpp:173](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:173)

```cpp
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
```
<!-- context:end -->

## Connections
- [[dot-cancelled()_4]] - `calls` [EXTRACTED]
- [[dot-eval()_1]] - `calls` [INFERRED]
- [[dot-report()_4]] - `calls` [EXTRACTED]
- [[EvalJobImpl]] - `method` [EXTRACTED]
- [[JobState]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Shell_Emission