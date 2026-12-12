---
source_file: "src/mesh/surface.cpp"
type: "code"
community: "Community 211"
location: "L282"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_211
---

# .Builder()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface.cpp]] · [src/mesh/surface.cpp:282](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/surface.cpp:282)

```cpp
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
```
<!-- context:end -->

## Connections
- [[dot-say()_1]] - `calls` [EXTRACTED]
- [[Builder]] - `method` [EXTRACTED]
- [[Evaluator]] - `references` [EXTRACTED]
- [[JobContext]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[SurfaceOptions]] - `references` [EXTRACTED]
- [[extract()]] - `calls` [EXTRACTED]
- [[norm()_2]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_211