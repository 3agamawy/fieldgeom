---
source_file: "src/mesh/surface.cpp"
type: "code"
community: "Community 9"
location: "L228"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_9
---

# Builder

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface.cpp]] · [src/mesh/surface.cpp:228](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/surface.cpp:228)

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
  }

  Surface run() {
    Cell root;
    root.size = units_;
    root.near_count = static_cast<std::uint32_t>(elements_.size());
    for (std::uint32_t e = 0; e < elements_.size(); ++e) near_.push_back(e);
    cells_.push_back(root);
    grow({0});
    constexpr int kRounds = 10;
    for (int round = 0; round < kRounds && !job_.cancelled(); ++round) {
      job_.report("drawing the surface", static_cast<double>(round) / kRounds);
      find_crossings();
      place_corners();
      make_triangles();
      const std::vector<std::uint32_t> again = check_triangles();
      if (again.empty() || round + 1 == kRounds) break;
      std::vector<std::uint32_t> fresh;
      for (const std::uint32_t c : again) split(c, fresh);
      if (fresh.empty()) break;
      grow(std::move(fresh));
    }
    if (job_.cancelled()) {
      Surface none;
      none.note = "cancelled";
      return none;
    }
    write();
    return std::move(out_);
  }

 private:
  Vec3 place(double x, double y, double z) const { return origin_ + unit_ * Vec3{x, y, z}; }

  void split(std::uint32_t c, std::vector<std::uint32_t>& fresh) {
    if (cells_[c].size < 2) return;
    if (cells_.size() + 8 > options_.max_cells) {
      out_.limited = true;
      return;
    }
    const std::uint32_t first = static_cast<std::uint32_t>(cells_.size());
    const Cell parent = cells_[c];
    cells_[c].child = first;
    cells_[c].live = false;
    for (std::uint32_t k = 0; k < 8; ++k) {
      Cell child = parent;
      child.size = parent.size / 2;
      child.x += (k & 1) != 0 ? child.size : 0;
      child.y += (k & 2) != 0 ? child.size : 0;
      child.z += (k & 4) != 0 ? child.size : 0;
      child.live = false;
      cells_.push_back(child);
      fresh.push_back(first + k);
    }
  }

  // Refines the given cells until none of them can hide anything: at most one smooth piece of
```
*… 320 more lines: [src/mesh/surface.cpp:228-627](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/surface.cpp:228)*
<!-- context:end -->

## Connections
- [[dot-Builder()_1]] - `method` [EXTRACTED]
- [[dot-centre()]] - `method` [EXTRACTED]
- [[dot-check_triangles()]] - `method` [EXTRACTED]
- [[dot-find_crossings()]] - `method` [EXTRACTED]
- [[dot-grow()_1]] - `method` [EXTRACTED]
- [[dot-locate()_1]] - `method` [EXTRACTED]
- [[dot-look()_1]] - `method` [EXTRACTED]
- [[dot-make_triangles()]] - `method` [EXTRACTED]
- [[dot-place()_1]] - `method` [EXTRACTED]
- [[dot-place_corners()]] - `method` [EXTRACTED]
- [[dot-run()_5]] - `method` [EXTRACTED]
- [[dot-size_of()_1]] - `method` [EXTRACTED]
- [[dot-split()]] - `method` [EXTRACTED]
- [[dot-step()]] - `method` [EXTRACTED]
- [[dot-write()_1]] - `method` [EXTRACTED]
- [[Cell_1]] - `references` [EXTRACTED]
- [[Crossing_1]] - `references` [EXTRACTED]
- [[Elements]] - `references` [EXTRACTED]
- [[Field]] - `references` [EXTRACTED]
- [[JobContext]] - `references` [EXTRACTED]
- [[Sheet]] - `references` [EXTRACTED]
- [[Surface_22]] - `references` [EXTRACTED]
- [[SurfaceOptions]] - `references` [EXTRACTED]
- [[Triangle_1]] - `contains` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[cell_of_]] - `defines` [EXTRACTED]
- [[cells__1]] - `defines` [EXTRACTED]
- [[corner_of_]] - `defines` [EXTRACTED]
- [[corners__1]] - `defines` [EXTRACTED]
- [[crossings_]] - `defines` [EXTRACTED]
- [[elements_]] - `defines` [EXTRACTED]
- [[field_]] - `defines` [EXTRACTED]
- [[longest_]] - `defines` [EXTRACTED]
- [[near__2]] - `defines` [EXTRACTED]
- [[only_solids_]] - `defines` [EXTRACTED]
- [[options__1]] - `defines` [EXTRACTED]
- [[origin_]] - `defines` [EXTRACTED]
- [[out__1]] - `defines` [EXTRACTED]
- [[sheets_]] - `defines` [EXTRACTED]
- [[surface.cpp]] - `contains` [EXTRACTED]
- [[triangles_]] - `defines` [EXTRACTED]
- [[uint32_t_70]] - `references` [EXTRACTED]
- [[unit_]] - `defines` [EXTRACTED]
- [[units_]] - `defines` [EXTRACTED]
- [[unordered_map_3]] - `references` [EXTRACTED]
- [[vector_60]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_9