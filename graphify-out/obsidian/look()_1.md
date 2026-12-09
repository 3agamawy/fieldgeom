---
source_file: "bench/formula_gaps.cpp"
type: "code"
community: "Community 345"
location: "L33"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_345
---

# look()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula_gaps.cpp]] · [bench/formula_gaps.cpp:33](vscode://file/C:/Users/3agamawy/fieldgeom/bench/formula_gaps.cpp:33)

```cpp
void look(const std::string& file, std::size_t count) {
  std::ifstream in(file, std::ios::binary);
  const std::string text((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
  fg::graph::Shape shape;
  fg::Diagnostics diagnostics;
  std::string why = "not a design";
  fg::compile::Formula formula;
  const bool read = fg::graph::from_json(text, shape, diagnostics);
  const auto program = read ? fg::compile::compile(shape.graph, shape.root).program : nullptr;
  if (program == nullptr || !fg::compile::make_formula(*program, formula, why)) {
    std::printf("%s: %s\n", file.c_str(), why.c_str());
    return;
  }
  const Clock::time_point start = Clock::now();
  bool edges = false;
  for (int round = 0; round < 20; ++round) {
    edges = fg::compile::make_edges(*program, formula);
  }
  const double took = std::chrono::duration<double>(Clock::now() - start).count() / 20.0;
  std::size_t space = 0;
  for (const f::Edge& e : formula.edges) {
    space += e.kind == f::kSpace ? 1 : 0;
  }
  std::printf("%zu edges%s, %zu pieces of other curves, %.3f ms\n", formula.edges.size() - space,
              edges ? "" : " (none)", space, 1e3 * took);
  const fg::boundary::Table table = fg::boundary::build(*program, 4);
  if (table.program == nullptr) {
    std::printf("%s: %s\n", file.c_str(), table.why.c_str());
    return;
  }
  const f::View view = formula.view();
  std::mt19937_64 rng(0x5eed'4ace);  // the points of engine_race.cpp
  const auto unit = [&rng] { return 1.4 * static_cast<double>(rng() >> 11) * 0x1.0p-53 - 0.2; };
  const fg::Box3 box = program->bounds;
  struct Kind {
    std::size_t times = 0;
    std::string example;
  };
  std::map<std::string, Kind> kinds;
  std::size_t exact = 0;
  std::size_t wrong = 0;
  for (std::size_t i = 0; i < count; ++i) {
    const fg::Vec3 p{box.lo.x + unit() * (box.hi.x - box.lo.x),
                     box.lo.y + unit() * (box.hi.y - box.lo.y),
                     box.lo.z + unit() * (box.hi.z - box.lo.z)};
    const f::Answer a = f::evaluate(view, f::point(view, p.x, p.y, p.z));
    const bool sure = a.state == f::kExact;
    exact += sure ? 1 : 0;
    if (sure && i % 16 != 0) {
      continue;
    }
    const fg::eval::Sample s = fg::eval::evaluate(*table.program, p).sample;
    const double slack = s.error_bound + 1e-6;
    if (s.status == fg::eval::Status::Certified &&
        (a.lo > s.value + slack || a.hi < s.value - slack)) {
      ++wrong;
    }
    if (sure) {
      continue;
    }
    const f::Step& step = formula.steps[a.step];
    const bool air = s.value > 0.0;
    char what[200];
    std::snprintf(what, sizeof what, "%s, %s missing, %s %s %u decides, face %u",
                  air ? "air" : "metal", a.hi == f::kFar ? "far end" : "near end",
                  step.flip != 0 ? "cut" : "solid", kShapes[step.shape], a.step, a.face);
    Kind& k = kinds[what];
    if (++k.times == 1) {
      char at[200];
      std::snprintf(at, sizeof at, "(%.3f, %.3f, %.3f) true %.5f, formula %.5f to %.5f", p.x, p.y,
                    p.z, s.value, static_cast<double>(a.lo), static_cast<double>(a.hi));
      k.example = at;
    }
  }
  std::printf("%s: %zu shapes, %zu of %zu exact (%.2f%%), %zu wrong\n", file.c_str(),
              formula.steps.size(), exact, count,
              100.0 * static_cast<double>(exact) / static_cast<double>(count), wrong);
  std::vector<std::pair<std::size_t, std::string>> most;
  for (const auto& [what, k] : kinds) {
    most.emplace_back(k.times, what + ": " + k.example);
```
*… 6 more lines: [bench/formula_gaps.cpp:33-118](vscode://file/C:/Users/3agamawy/fieldgeom/bench/formula_gaps.cpp:33)*
<!-- context:end -->

## Connections
- [[dot-view()_1]] - `calls` [INFERRED]
- [[formula_gaps.cpp]] - `contains` [EXTRACTED]
- [[main()_8]] - `calls` [EXTRACTED]
- [[size_t_42]] - `references` [EXTRACTED]
- [[string_81]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_345