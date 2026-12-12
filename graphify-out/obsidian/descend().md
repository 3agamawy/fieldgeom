---
source_file: "src/view/cells.cpp"
type: "code"
community: "Community 246"
location: "L43"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_246
---

# descend()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cells.cpp]] · [src/view/cells.cpp:43](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/cells.cpp:43)

```cpp
// Goes down from the coarsest cells to those of side `size`, and at each size keeps the cells that
// the field does not clear. `only`, when not empty: nothing but the cells that touch one of these
// boxes is looked at. False: cancelled, or more cells than `most` (then `limited`).
bool descend(const compile::Program& program, const eval::Evaluator& evaluator, double size,
             std::uint32_t levels, const CellOptions& options, std::span<const Box3> only,
             JobContext& job, Found& out, std::uint64_t& asked, bool& limited) {
  const Box3& bounds = program.bounds;
  const auto wanted = [&](const Cell& c, double side) {
    const Box3 box = box_of(c, side);
    return touch(box, bounds) && (only.empty() || touches_any(box, only));
  };
  double side = std::ldexp(size, static_cast<int>(levels));
  std::vector<Cell> now;
  const auto first = [&](double v) { return static_cast<std::int32_t>(std::floor(v / side)); };
  for (std::int32_t i = first(bounds.lo.x); i <= first(bounds.hi.x); ++i) {
    for (std::int32_t j = first(bounds.lo.y); j <= first(bounds.hi.y); ++j) {
      for (std::int32_t k = first(bounds.lo.z); k <= first(bounds.hi.z); ++k) {
        const Cell c{i, j, k};
        if (wanted(c, side)) now.push_back(c);
      }
    }
  }
  eval::EvalOptions how;
  how.gradient = false;
  how.within_mm = options.within_mm;
  const std::size_t batch = std::max<std::size_t>(1, evaluator.batch());
  std::vector<Vec3> points;
  std::vector<eval::Sample> samples;
  for (std::uint32_t level = 0;; ++level) {
    side = std::ldexp(size, static_cast<int>(levels - level));
    const double reach = 0.5 * std::sqrt(3.0) * side * (1.0 + 1e-9);
    points.resize(now.size());
    samples.resize(now.size());
    for (std::size_t n = 0; n < now.size(); ++n) {
      points[n] = {(now[n].i + 0.5) * side, (now[n].j + 0.5) * side, (now[n].k + 0.5) * side};
    }
    for (std::size_t at = 0; at < points.size(); at += batch) {
      if (job.cancelled()) return false;
      const std::size_t count = std::min(batch, points.size() - at);
      evaluator.eval(std::span<const Vec3>(points).subspan(at, count), how,
                     std::span<eval::Sample>(samples).subspan(at, count));
    }
    asked += points.size();
    std::vector<Cell> kept;
    std::vector<std::uint8_t> open;
    for (std::size_t n = 0; n < now.size(); ++n) {
      const eval::Sample& s = samples[n];
      const bool known = s.status != eval::Status::Unknown && std::isfinite(s.error_bound);
      if (known && std::abs(s.value) - s.error_bound > reach) continue;  // no surface in here
      kept.push_back(now[n]);
      open.push_back(known ? 0 : 1);
    }
    if (level == levels) {
      if (kept.size() > options.most) {
        limited = true;
        return false;
      }
      out.cells = std::move(kept);
      out.open = std::move(open);
      return true;
    }
    if (kept.size() > options.most) {
      limited = true;
      return false;
    }
    const double half = 0.5 * side;
    now.clear();
    for (const Cell& c : kept) {
      for (int a = 0; a < 8; ++a) {
        const Cell child{2 * c.i + (a & 1), 2 * c.j + ((a >> 1) & 1), 2 * c.k + ((a >> 2) & 1)};
        if (wanted(child, half)) now.push_back(child);
      }
    }
    job.report("finding the cells of the surface",
               static_cast<double>(level + 1) / static_cast<double>(levels + 1));
  }
}
```
<!-- context:end -->

## Connections
- [[dot-batch()_4]] - `calls` [INFERRED]
- [[dot-cancelled()]] - `calls` [INFERRED]
- [[dot-eval()_3]] - `calls` [INFERRED]
- [[dot-report()]] - `calls` [INFERRED]
- [[Box3]] - `references` [EXTRACTED]
- [[CellOptions]] - `references` [EXTRACTED]
- [[Evaluator]] - `references` [EXTRACTED]
- [[Found_1]] - `references` [EXTRACTED]
- [[JobContext]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[box_of()_1]] - `calls` [EXTRACTED]
- [[cells.cpp]] - `contains` [EXTRACTED]
- [[refill()_1]] - `calls` [EXTRACTED]
- [[span_23]] - `references` [EXTRACTED]
- [[surface_cells()]] - `calls` [EXTRACTED]
- [[touch()_1]] - `calls` [INFERRED]
- [[touches_any()]] - `calls` [EXTRACTED]
- [[uint32_t_50]] - `references` [EXTRACTED]
- [[uint64_t_33]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_246