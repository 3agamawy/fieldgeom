---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 54"
location: "L593"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_54
---

# .run()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::ScanJob::Impl::run` · in [[engine.cpp]] · [src/api/engine.cpp:593](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:593)

```cpp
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
```
<!-- context:end -->

## Connections
- [[dot-cancelled()_5]] - `calls` [EXTRACTED]
- [[dot-report()_8]] - `calls` [EXTRACTED]
- [[JobState]] - `references` [EXTRACTED]
- [[ScanJobImpl]] - `method` [EXTRACTED]
- [[scan_report()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_54