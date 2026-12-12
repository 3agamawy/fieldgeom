---
source_file: "src/mesh/surface.cpp"
type: "code"
community: "Community 179"
location: "L280"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_179
---

# Builder

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface.cpp]] · [src/mesh/surface.cpp:280](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/surface.cpp:280)

```cpp
class Builder {
 public:
  Builder(const compile::Program& program, const eval::Evaluator& evaluator,
          const SurfaceOptions& options, JobContext& job)
      : elements_(program), field_(evaluator, job), options_(options), job_(job) {
    const Vec3 size = program.bounds.hi - program.bounds.lo;
    longest_ = std::max({size.x, size.y, size.z});
    out_.tolerance = options.tolerance > 0.0 ? options.tolerance : norm(size) / 4000.0;
    field_.within(out_.tolerance / 4);
    only_solids_ = std::none_of(program.tape.begin(), program.tape.end(), [](const auto& i) {
      return i.op != compile::Op::Leaf && i.op != compile::Op::Min;
    });
    for (std::uint32_t e = 0; e < elements_.size(); ++e) {
      only_solids_ = only_solids_ && elements_.blob(e);
    }
    // The smallest cell is about two tolerances wide. The grid stands a little off centre, so
    // that its planes do not fall into the planes of a symmetric part.
    const double side = 1.1 * longest_;
    while (side / units_ > 2.0 * out_.tolerance && units_ < 4096) units_ *= 2;
    unit_ = side / units_;
    out_.smallest_cell = unit_;
    const Vec3 centre = 0.5 * (program.bounds.lo + program.bounds.hi);
    origin_ = centre - Vec3{0.5 * side, 0.5 * side, 0.5 * side} + unit_ * Vec3{0.382, 0.414, 0.446};
    field_.on_piece = [this](std::size_t done, std::size_t of) { say(done, of); };
  }

  Surface run() {
    Cell root;
    root.size = units_;
    root.near_count = static_cast<std::uint32_t>(elements_.size());
    for (std::uint32_t e = 0; e < elements_.size(); ++e) near_.push_back(e);
    cells_.push_back(root);
    started_ = Clock::now();
    begin(0, "");
    SurfaceTimes& t = out_.times;
    Clock::time_point at = Clock::now();
    grow({0});
    t.grow += since(at);
    constexpr int kRounds = 10;
    for (int round = 0; round < kRounds && !job_.cancelled(); ++round) {
      round_ = round + 1;
      t.rounds = round + 1;
      at = Clock::now();
      begin(0, "where the surface crosses the cells");
      find_crossings();
      t.crossings += since(at);
      at = Clock::now();
      begin(1, "corners");
      place_corners();
      t.corners += since(at);
      at = Clock::now();
      begin(2, "triangles");
      make_triangles();
      t.triangles += since(at);
      at = Clock::now();
      begin(3, "checking the triangles");
      const std::vector<std::uint32_t> again = check_triangles();
      t.check += since(at);
      if (again.empty() || round + 1 == kRounds) break;
      if (options_.on_round && !job_.cancelled() &&
          since(pictured_ ? last_picture_ : started_) >=
              (pictured_ ? options_.picture_every : options_.first_picture)) {
        at = Clock::now();
        picture();
        t.write += since(at);
      }
      at = Clock::now();
      begin(4, "finer cells");
      std::vector<std::uint32_t> fresh;
      for (const std::uint32_t c : again) split(c, fresh);
      if (fresh.empty()) break;
      grow(std::move(fresh));
      t.grow += since(at);
    }
    if (job_.cancelled()) {
      Surface none;
      none.note = "cancelled";
      return none;
    }
    at = Clock::now();
```
*… 320 more lines: [src/mesh/surface.cpp:280-679](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/surface.cpp:280)*
<!-- context:end -->

## Connections
- [[dot-Builder()_2]] - `method` [EXTRACTED]
- [[dot-begin()]] - `method` [EXTRACTED]
- [[dot-centre()]] - `method` [EXTRACTED]
- [[dot-check_triangles()]] - `method` [EXTRACTED]
- [[dot-find_crossings()]] - `method` [EXTRACTED]
- [[dot-grow()_1]] - `method` [EXTRACTED]
- [[dot-locate()_1]] - `method` [EXTRACTED]
- [[dot-look()_1]] - `method` [EXTRACTED]
- [[dot-make_triangles()]] - `method` [EXTRACTED]
- [[dot-picture()_2]] - `method` [EXTRACTED]
- [[dot-place()_1]] - `method` [EXTRACTED]
- [[dot-place_corners()]] - `method` [EXTRACTED]
- [[dot-run()_5]] - `method` [EXTRACTED]
- [[dot-say()_1]] - `method` [EXTRACTED]
- [[dot-size_of()_1]] - `method` [EXTRACTED]
- [[dot-split()]] - `method` [EXTRACTED]
- [[dot-step()]] - `method` [EXTRACTED]
- [[dot-write()_2]] - `method` [EXTRACTED]
- [[Cell_2]] - `references` [EXTRACTED]
- [[Crossing_1]] - `references` [EXTRACTED]
- [[Elements]] - `references` [EXTRACTED]
- [[Field]] - `references` [EXTRACTED]
- [[JobContext]] - `references` [EXTRACTED]
- [[Sheet]] - `references` [EXTRACTED]
- [[Surface_21]] - `references` [EXTRACTED]
- [[SurfaceOptions]] - `references` [EXTRACTED]
- [[Triangle_1]] - `contains` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[asks_]] - `defines` [EXTRACTED]
- [[cell_of_]] - `defines` [EXTRACTED]
- [[cells_]] - `defines` [EXTRACTED]
- [[corner_of_]] - `defines` [EXTRACTED]
- [[corners_]] - `defines` [EXTRACTED]
- [[crossings_]] - `defines` [EXTRACTED]
- [[elements_]] - `defines` [EXTRACTED]
- [[field_]] - `defines` [EXTRACTED]
- [[kSteps]] - `defines` [EXTRACTED]
- [[last_]] - `defines` [EXTRACTED]
- [[last_picture_]] - `defines` [EXTRACTED]
- [[longest_]] - `defines` [EXTRACTED]
- [[name__1]] - `defines` [EXTRACTED]
- [[near__1]] - `defines` [EXTRACTED]
- [[only_solids_]] - `defines` [EXTRACTED]
- [[options_]] - `defines` [EXTRACTED]
- [[origin_]] - `defines` [EXTRACTED]
- [[out_]] - `defines` [EXTRACTED]
- [[pictured_]] - `defines` [EXTRACTED]
- [[round_]] - `defines` [EXTRACTED]
- [[sheets_]] - `defines` [EXTRACTED]
- [[started_]] - `defines` [EXTRACTED]
- [[sub_]] - `defines` [EXTRACTED]
- [[surface.cpp]] - `contains` [EXTRACTED]
- [[time_point_6]] - `references` [EXTRACTED]
- [[triangles_]] - `defines` [EXTRACTED]
- [[uint32_t_76]] - `references` [EXTRACTED]
- [[unit_]] - `defines` [EXTRACTED]
- [[units_]] - `defines` [EXTRACTED]
- [[unordered_map_4]] - `references` [EXTRACTED]
- [[vector_107]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_179