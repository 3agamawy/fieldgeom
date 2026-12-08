---
source_file: "bench/design_speed.cpp"
type: "code"
community: "Community 69"
location: "L400"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_69
---

# versions()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[design_speed.cpp]] · [bench/design_speed.cpp:400](vscode://file/C:/Users/3agamawy/fieldgeom/bench/design_speed.cpp:400)

```cpp
// Versions of a design a second, each with one simulation. 0: it has no parameter.
double versions(const Case& c, bool table, std::size_t count, fg::gpu::BrickEngine& by_formula,
                std::span<const brick::Ball> body, unsigned threads, std::string& why) {
  if (c.shape.graph.params().empty()) {
    return 0.0;
  }
  const fg::graph::Param first = c.shape.graph.params()[0];
  const std::size_t runs = c.poses.size() / (kRaster * kRaster);
  std::vector<brick::Pose> poses;
  for (std::uint32_t k = 0; k < count; ++k) {
    const std::size_t from = (k % runs) * kRaster * kRaster;
    for (std::size_t i = 0; i < kRaster * kRaster; ++i) {
      poses.push_back(c.poses[from + i]);
      poses.back().run = table ? 0U : k;
      poses.back().design = table ? 0U : k;
    }
  }
  const Clock::time_point start = Clock::now();
  std::vector<fg::compile::Formula> formulas(count);
  std::vector<fg::prim::formula::View> views;
  fg::gpu::ScoreReport report;
  for (std::size_t k = 0; k < count; ++k) {
    fg::graph::Shape version = c.shape;
    fg::Diagnostics diagnostics;
    const fg::graph::Command change = fg::graph::SetParam{
        first.id, first.value * (1.0 - 0.1 * static_cast<double>(k) / static_cast<double>(count))};
    if (!fg::graph::apply(version, std::span(&change, 1), diagnostics)) {
      why = "a version is not possible";
      return 0.0;
    }
    const auto program = fg::compile::compile(version.graph, version.root).program;
    if (program == nullptr) {
      why = "a version is not possible";
      return 0.0;
    }
    if (!table) {
      if (!fg::compile::make_formula(*program, formulas[k], why)) {
        return 0.0;
      }
      views.push_back(formulas[k].view());
      continue;
    }
    const fg::boundary::Table made = fg::boundary::build(*program);
    const auto engine = on_gpu(made, why);
    if (engine == nullptr) {
      return 0.0;
    }
    const fg::brep::Stand stand{made.solid.get(), {}};
    fg::gpu::BrickEngine* const engines[] = {engine.get()};
    std::vector<brick::Score> score(1);
    if (!fg::gpu::score(
            engines, std::span(&stand, 1), body,
            std::span<const brick::Pose>(poses).subspan(k * kRaster * kRaster, kRaster * kRaster),
            kTolerance, score, threads, report, why)) {
      return 0.0;
    }
  }
  if (!table) {
    fg::gpu::BrickEngine* const engines[] = {&by_formula};
    std::vector<brick::Score> scores(count);
    if (!by_formula.designs(views, why) ||
        !fg::gpu::score(engines, {}, body, poses, kTolerance, scores, threads, report, why)) {
      return 0.0;
    }
  }
  return static_cast<double>(count) / since(start);
}
```
<!-- context:end -->

## Connections
- [[dot-designs()]] - `calls` [INFERRED]
- [[Ball]] - `references` [EXTRACTED]
- [[BrickEngine]] - `references` [EXTRACTED]
- [[Case_2]] - `references` [EXTRACTED]
- [[compare()_2]] - `calls` [EXTRACTED]
- [[design_speed.cpp]] - `contains` [EXTRACTED]
- [[on_gpu()]] - `calls` [EXTRACTED]
- [[since()_4]] - `calls` [EXTRACTED]
- [[size_t_33]] - `references` [EXTRACTED]
- [[span_25]] - `references` [EXTRACTED]
- [[string_81]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_69