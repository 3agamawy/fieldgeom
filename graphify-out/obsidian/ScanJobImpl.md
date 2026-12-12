---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 99"
location: "L583"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_99
---

# ScanJob::Impl

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::ScanJob::Impl` · in [[engine.cpp]] · [src/api/engine.cpp:583](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:583)

```cpp
// ------------------------------------------------------------------- the checks (#9, #11)
struct ScanJob::Impl final : Job::Core {
  std::shared_ptr<const Scene> scene;
  ScanRequest request;
  unsigned threads = 1;
  std::shared_ptr<GpuKeeper> keeper;
  std::vector<eval::Sample> samples;
  ScanReport result;
  std::shared_ptr<const view::WitnessCache> points;
  GpuUse use;

  JobState run() {
    if (scene == nullptr || scene->program == nullptr) {
      failure = scene == nullptr ? "there is no scene to compare with" : "the scene has no field";
      return JobState::Failed;
    }
    if (request.mesh.points.empty()) {
      failure = "the scan holds no point";
      return JobState::Failed;
    }
    // The deviations, as an evaluation gives them.
    {
      const eval::EvalOptions& options = request.options;
      const Way way = options.certify != eval::Certify::None ? Way::Exact : Way::Formula;
      const bool quick = options.within_mm > 0.0;
      const Chosen chosen(quick ? keeper.get() : nullptr, quick ? kNoCard : kExact, scene, way,
                          threads, use);
      const std::vector<Vec3>& at = request.mesh.points;
      const std::size_t piece =
          chosen.card != nullptr ? std::size_t{1} << 21 : std::size_t{1024} * threads;
      std::vector<eval::Sample> out(at.size());
      for (std::size_t from = 0; from < at.size(); from += piece) {
        if (cancelled()) return JobState::Cancelled;
        const std::size_t n = std::min(piece, at.size() - from);
        chosen.evaluator->eval(std::span<const Vec3>(at).subspan(from, n), options,
                               std::span<eval::Sample>(out).subspan(from, n));
        report("deviations", 0.7 * static_cast<double>(from + n) / static_cast<double>(at.size()));
      }
      chosen.report(use);
      samples = std::move(out);
    }
    // The other way round: points of the part, and whether the scan shows them.
    points = request.points;
    if (points == nullptr) {
      report("points of the part", 0.7);
      const std::unique_ptr<eval::Evaluator> reference =
          eval::make_reference_evaluator(scene->program, threads);
      view::WitnessOptions how;
      how.spacing = request.report.spacing;
      how.pieces = false;  // the points are counted by face, not drawn
      auto made = std::make_shared<view::WitnessCache>(
          view::witnesses(*scene->program, *reference, how, *this));
      if (cancelled()) return JobState::Cancelled;
      points = std::move(made);
    }
    report("coverage", 0.9);
    result = scan_report(samples, request.mesh, *points, request.report);
    return cancelled() ? JobState::Cancelled : JobState::Succeeded;
  }
};
```
<!-- context:end -->

## Connections
- [[dot-run()_12]] - `method` [EXTRACTED]
- [[Core_1]] - `inherits` [EXTRACTED]
- [[GpuKeeper_2]] - `references` [EXTRACTED]
- [[GpuUse_7]] - `references` [EXTRACTED]
- [[Sample_23]] - `references` [EXTRACTED]
- [[ScanReport]] - `references` [EXTRACTED]
- [[ScanRequest]] - `references` [EXTRACTED]
- [[Scene_40]] - `references` [EXTRACTED]
- [[WitnessCache]] - `references` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[keeper_3]] - `defines` [EXTRACTED]
- [[points_39]] - `defines` [EXTRACTED]
- [[request_4]] - `defines` [EXTRACTED]
- [[result_9]] - `defines` [EXTRACTED]
- [[samples_10]] - `defines` [EXTRACTED]
- [[scene_45]] - `defines` [EXTRACTED]
- [[shared_ptr_57]] - `references` [EXTRACTED]
- [[threads_11]] - `defines` [EXTRACTED]
- [[use_8]] - `defines` [EXTRACTED]
- [[vector_166]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_99