---
source_file: "bench/design_speed.cpp"
type: "code"
community: "Community 69"
location: "L402"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_69
---

# versions()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[design_speed.cpp]] · [bench/design_speed.cpp:402](vscode://file/C:/Users/3agamawy/fieldgeom/bench/design_speed.cpp:402)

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
  const auto make = [&](std::size_t k) -> std::shared_ptr<const fg::compile::Program> {
    fg::graph::Shape version = c.shape;
    fg::Diagnostics diagnostics;
    const fg::graph::Command change = fg::graph::SetParam{
        first.id, first.value * (1.0 - 0.1 * static_cast<double>(k) / static_cast<double>(count))};
    return fg::graph::apply(version, std::span(&change, 1), diagnostics)
               ? fg::compile::compile(version.graph, version.root).program
               : nullptr;
  };
  if (!table) {
    std::atomic<std::size_t> next{0};
    std::atomic<bool> good{true};
    std::vector<std::jthread> pool;
    for (unsigned t = 0; t < std::max(1U, threads); ++t) {
      pool.emplace_back([&] {
        for (std::size_t k = next++; k < count; k = next++) {
          const auto program = make(k);
          std::string ignored;
          if (program == nullptr || !fg::compile::make_formula(*program, formulas[k], ignored)) {
            good = false;
            return;
          }
          fg::compile::make_edges(*program, formulas[k]);
        }
      });
    }
    pool.clear();
    if (!good) {
      why = "a version is not possible";
      return 0.0;
    }
    for (const fg::compile::Formula& f : formulas) {
      views.push_back(f.view());
    }
  }
  for (std::size_t k = 0; k < count && table; ++k) {
    const auto program = make(k);
    if (program == nullptr) {
      why = "a version is not possible";
      return 0.0;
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
```
*… 7 more lines: [bench/design_speed.cpp:401-487](vscode://file/C:/Users/3agamawy/fieldgeom/bench/design_speed.cpp:401)*
<!-- context:end -->

## Connections
- [[dot-designs()]] - `calls` [INFERRED]
- [[Ball]] - `references` [EXTRACTED]
- [[BrickEngine]] - `references` [EXTRACTED]
- [[Case_2]] - `references` [EXTRACTED]
- [[compare()_2]] - `calls` [EXTRACTED]
- [[design_speed.cpp]] - `contains` [EXTRACTED]
- [[on_gpu()]] - `calls` [EXTRACTED]
- [[since()_8]] - `calls` [EXTRACTED]
- [[size_t_52]] - `references` [EXTRACTED]
- [[span_31]] - `references` [EXTRACTED]
- [[string_101]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_69