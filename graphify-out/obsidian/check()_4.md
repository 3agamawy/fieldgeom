---
source_file: "bench/design_speed.cpp"
type: "code"
community: "Community 69"
location: "L124"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_69
---

# check()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[design_speed.cpp]] · [bench/design_speed.cpp:124](vscode://file/C:/Users/3agamawy/fieldgeom/bench/design_speed.cpp:124)

```cpp
bool check(const std::string& file, std::size_t runs, fg::gpu::BrickEngine& formulas,
           unsigned threads) {
  std::printf("%s\n", file.c_str());
  std::string why;
  // Ready by the formula.
  Clock::time_point start = Clock::now();
  std::ifstream in(file, std::ios::binary);
  const std::string text((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
  fg::graph::Shape shape;
  fg::Diagnostics diagnostics;
  if (!fg::graph::from_json(text, shape, diagnostics)) {
    return fail("the file", "not a design");
  }
  const auto program = fg::compile::compile(shape.graph, shape.root).program;
  fg::compile::Formula formula;
  if (program == nullptr || !fg::compile::make_formula(*program, formula, why)) {
    return fail("the formula", why);
  }
  const fg::prim::formula::View view = formula.view();
  if (!formulas.designs(std::span(&view, 1), why)) {
    return fail("the GPU", why);
  }
  const double ready_formula = since(start);
  // Ready by the table and the bricks, from the program on.
  start = Clock::now();
  const fg::boundary::Table table = fg::boundary::build(*program);
  if (table.solid == nullptr) {
    return fail("the table", table.why);
  }
  const double made_table = since(start);
  const auto bricks = fg::brep::build_bricks(table.solid, fg::brep::motion_options());
  const auto tables = fg::brep::brick_tables(*table.solid, fg::brep::motion_options());
  double built = 0.0;
  if (bricks == nullptr || tables == nullptr) {
    return fail("the bricks", "none");
  }
  const auto engine = fg::gpu::BrickEngine::build(*tables, built, why);
  if (engine == nullptr) {
    return fail("the GPU", why);
  }
  std::printf("  ready: formula %.2f ms (%zu shapes), table and bricks %.0f ms\n",
              1e3 * ready_formula, formula.steps.size(), 1e3 * (made_table + built));

  const std::vector<brick::Ball> body = tool();
  const fg::brep::Stand stand{table.solid.get(), {}};
  fg::gpu::BrickEngine* const by_bricks[] = {engine.get()};
  fg::gpu::BrickEngine* const by_formula[] = {&formulas};
  bool good = true;
  for (const bool tilt : {false, true}) {
    const std::vector<brick::Pose> poses = passes(*bricks, runs, tilt, threads);
    std::vector<brick::Score> truth(runs);
    std::vector<brick::Score> said(runs);
    fg::gpu::ScoreReport slow;
    fg::gpu::ScoreReport fast;
    for (int round = 0; round < 2; ++round) {  // the first one also makes room on the GPU
      if (!fg::gpu::score(by_bricks, std::span(&stand, 1), body, poses, kTolerance, truth, threads,
                          slow, why) ||
          !fg::gpu::score(by_formula, {}, body, poses, kTolerance, said, threads, fast, why)) {
        return fail("the simulations", why);
      }
    }
    start = Clock::now();
    why = fg::brep::check_poses(body, poses, runs, 1);
    const double looked = since(start);
    const brick::Placed alone = brick::placed(bricks->view());
    const float reach = brick::reach_of(body);
    std::size_t wrong = 0;
    std::size_t at_limit = 0;
    std::size_t hits = 0;
    std::size_t unsure = 0;
    std::size_t same = 0;
    for (std::size_t i = 0; i < runs; ++i) {
      const brick::Score& t = truth[i];
      const brick::Score& s = said[i];
      bool bad =
          s.at_least > t.clearance + t.bound + 1e-5F || s.clearance + s.bound < t.at_least - 1e-5F;
      // Where the counts differ, place by place: only one right at the limit may.
      for (std::size_t k = i * kRaster * kRaster;
           (s.gouging > t.gouging || s.gouging + s.unsure < t.gouging) &&
           k < (i + 1) * kRaster * kRaster;
```
*… 80 more lines: [bench/design_speed.cpp:124-283](vscode://file/C:/Users/3agamawy/fieldgeom/bench/design_speed.cpp:124)*
<!-- context:end -->

## Connections
- [[dot-designs()]] - `calls` [INFERRED]
- [[dot-params()]] - `calls` [INFERRED]
- [[dot-view()_1]] - `calls` [INFERRED]
- [[BrickEngine]] - `references` [EXTRACTED]
- [[design_speed.cpp]] - `contains` [EXTRACTED]
- [[fail()]] - `calls` [EXTRACTED]
- [[full_score()]] - `calls` [INFERRED]
- [[main()_12]] - `calls` [EXTRACTED]
- [[passes()]] - `calls` [EXTRACTED]
- [[since()_8]] - `calls` [EXTRACTED]
- [[size_t_50]] - `references` [EXTRACTED]
- [[string_102]] - `references` [EXTRACTED]
- [[tool()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_69