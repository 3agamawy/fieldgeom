---
source_file: "src/view/cells.cpp"
type: "code"
community: "Community 246"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_246
---

# cells.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/view/cells.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/cells.cpp) · 204 lines

Recent commits:

- 2026-12-11 · `e7fd5d6b8` · Phase 1.5: three surface paths, scan read-outs, curvature, making checks, round features and their edits

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
```

> [!abstract]- Full source (204 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> #include "fieldgeom/view/cells.h"
>
> #include <algorithm>
> #include <cmath>
> #include <cstddef>
> #include <utility>
>
> namespace fg::view {
>
> namespace {
>
> constexpr std::uint32_t kMostLevels = 30;
>
> struct Found {
>   std::vector<Cell> cells;
>   std::vector<std::uint8_t> open;
> };
>
> Box3 box_of(const Cell& c, double side) {
>   return {{c.i * side, c.j * side, c.k * side},
>           {(c.i + 1) * side, (c.j + 1) * side, (c.k + 1) * side}};
> }
>
> bool touches_any(const Box3& box, std::span<const Box3> boxes) {
>   for (const Box3& b : boxes) {
>     if (touch(box, b)) return true;
>   }
>   return false;
> }
>
> std::uint32_t levels_for(const Box3& bounds, double size) {
>   const double longest =
>       std::max({bounds.hi.x - bounds.lo.x, bounds.hi.y - bounds.lo.y, bounds.hi.z - bounds.lo.z});
>   std::uint32_t levels = 0;
>   while (levels < kMostLevels && std::ldexp(size, static_cast<int>(levels)) < longest) ++levels;
>   return levels;
> }
>
> // Goes down from the coarsest cells to those of side `size`, and at each size keeps the cells that
> // the field does not clear. `only`, when not empty: nothing but the cells that touch one of these
> // boxes is looked at. False: cancelled, or more cells than `most` (then `limited`).
> bool descend(const compile::Program& program, const eval::Evaluator& evaluator, double size,
>              std::uint32_t levels, const CellOptions& options, std::span<const Box3> only,
>              JobContext& job, Found& out, std::uint64_t& asked, bool& limited) {
>   const Box3& bounds = program.bounds;
>   const auto wanted = [&](const Cell& c, double side) {
>     const Box3 box = box_of(c, side);
>     return touch(box, bounds) && (only.empty() || touches_any(box, only));
>   };
>   double side = std::ldexp(size, static_cast<int>(levels));
>   std::vector<Cell> now;
>   const auto first = [&](double v) { return static_cast<std::int32_t>(std::floor(v / side)); };
>   for (std::int32_t i = first(bounds.lo.x); i <= first(bounds.hi.x); ++i) {
>     for (std::int32_t j = first(bounds.lo.y); j <= first(bounds.hi.y); ++j) {
>       for (std::int32_t k = first(bounds.lo.z); k <= first(bounds.hi.z); ++k) {
>         const Cell c{i, j, k};
>         if (wanted(c, side)) now.push_back(c);
>       }
>     }
>   }
>   eval::EvalOptions how;
>   how.gradient = false;
>   how.within_mm = options.within_mm;
>   const std::size_t batch = std::max<std::size_t>(1, evaluator.batch());
>   std::vector<Vec3> points;
>   std::vector<eval::Sample> samples;
>   for (std::uint32_t level = 0;; ++level) {
>     side = std::ldexp(size, static_cast<int>(levels - level));
>     const double reach = 0.5 * std::sqrt(3.0) * side * (1.0 + 1e-9);
>     points.resize(now.size());
>     samples.resize(now.size());
>     for (std::size_t n = 0; n < now.size(); ++n) {
>       points[n] = {(now[n].i + 0.5) * side, (now[n].j + 0.5) * side, (now[n].k + 0.5) * side};
>     }
>     for (std::size_t at = 0; at < points.size(); at += batch) {
>       if (job.cancelled()) return false;
>       const std::size_t count = std::min(batch, points.size() - at);
>       evaluator.eval(std::span<const Vec3>(points).subspan(at, count), how,
>                      std::span<eval::Sample>(samples).subspan(at, count));
>     }
>     asked += points.size();
>     std::vector<Cell> kept;
>     std::vector<std::uint8_t> open;
>     for (std::size_t n = 0; n < now.size(); ++n) {
>       const eval::Sample& s = samples[n];
>       const bool known = s.status != eval::Status::Unknown && std::isfinite(s.error_bound);
>       if (known && std::abs(s.value) - s.error_bound > reach) continue;  // no surface in here
>       kept.push_back(now[n]);
>       open.push_back(known ? 0 : 1);
>     }
>     if (level == levels) {
>       if (kept.size() > options.most) {
>         limited = true;
>         return false;
>       }
>       out.cells = std::move(kept);
>       out.open = std::move(open);
>       return true;
>     }
>     if (kept.size() > options.most) {
>       limited = true;
>       return false;
>     }
>     const double half = 0.5 * side;
>     now.clear();
>     for (const Cell& c : kept) {
>       for (int a = 0; a < 8; ++a) {
>         const Cell child{2 * c.i + (a & 1), 2 * c.j + ((a >> 1) & 1), 2 * c.k + ((a >> 2) & 1)};
>         if (wanted(child, half)) now.push_back(child);
>       }
>     }
>     job.report("finding the cells of the surface",
>                static_cast<double>(level + 1) / static_cast<double>(levels + 1));
>   }
> }
>
> void sort_together(std::vector<Cell>& cells, std::vector<std::uint8_t>& open) {
>   std::vector<std::size_t> order(cells.size());
>   for (std::size_t n = 0; n < order.size(); ++n) order[n] = n;
>   std::sort(order.begin(), order.end(),
>             [&](std::size_t a, std::size_t b) { return cells[a] < cells[b]; });
>   std::vector<Cell> c(cells.size());
>   std::vector<std::uint8_t> o(open.size());
>   for (std::size_t n = 0; n < order.size(); ++n) {
>     c[n] = cells[order[n]];
>     o[n] = open[order[n]];
>   }
>   cells = std::move(c);
>   open = std::move(o);
> }
>
> }  // namespace
>
> double SurfaceCells::half_diagonal() const { return 0.5 * std::sqrt(3.0) * size; }
>
> double cell_size(const compile::Program& program, const CellOptions& options) {
>   if (options.size > 0.0 && std::isfinite(options.size)) return options.size;
>   const Box3& b = program.bounds;
>   if (!b.is_finite()) return 0.0;
>   const double longest = std::max({b.hi.x - b.lo.x, b.hi.y - b.lo.y, b.hi.z - b.lo.z});
>   return longest > 0.0 ? longest / 256.0 : 0.0;
> }
>
> SurfaceCells surface_cells(const compile::Program& program, const eval::Evaluator& evaluator,
>                            const CellOptions& options, JobContext& job) {
>   SurfaceCells out;
>   if (!program.bounds.is_finite()) {
>     out.note = "the shape has no end: there is no box to lay the grid in";
>     return out;
>   }
>   out.size = cell_size(program, options);
>   if (!(out.size > 0.0)) {
>     out.note = "the shape has no size";
>     return out;
>   }
>   out.levels = options.levels != 0 ? options.levels : levels_for(program.bounds, out.size);
>   Found found;
>   if (!descend(program, evaluator, out.size, out.levels, options, {}, job, found, out.asked,
>                out.limited)) {
>     out.note = out.limited ? "more cells than allowed: ask for larger ones" : "cancelled";
>     return out;
>   }
>   out.cells = std::move(found.cells);
>   out.open = std::move(found.open);
>   sort_together(out.cells, out.open);
>   return out;
> }
>
> bool refill(SurfaceCells& cells, const compile::Program& program, const eval::Evaluator& evaluator,
>             std::span<const Box3> dirty, const CellOptions& options, JobContext& job,
>             std::vector<Cell>* looked_at) {
>   if (!(cells.size > 0.0) || !program.bounds.is_finite()) return false;
>   if (looked_at != nullptr) looked_at->clear();
>   if (dirty.empty()) return true;
>   Found found;
>   bool limited = false;
>   std::uint64_t asked = 0;
>   if (!descend(program, evaluator, cells.size, cells.levels, options, dirty, job, found, asked,
>                limited)) {
>     return false;
>   }
>   cells.asked += asked;
>   std::vector<Cell> all;
>   std::vector<std::uint8_t> open;
>   for (std::size_t n = 0; n < cells.cells.size(); ++n) {
>     if (touches_any(cells.box(cells.cells[n]), dirty)) continue;
>     all.push_back(cells.cells[n]);
>     open.push_back(cells.open[n]);
>   }
>   all.insert(all.end(), found.cells.begin(), found.cells.end());
>   open.insert(open.end(), found.open.begin(), found.open.end());
>   sort_together(all, open);
>   if (all.size() > options.most) return false;
>   if (looked_at != nullptr) {
>     *looked_at = std::move(found.cells);
>     std::sort(looked_at->begin(), looked_at->end());
>   }
>   cells.cells = std::move(all);
>   cells.open = std::move(open);
>   return true;
> }
>
> }  // namespace fg::view
> ```
<!-- context:end -->

## Connections
- [[Found_1]] - `contains` [EXTRACTED]
- [[SurfaceCellshalf_diagonal()]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[box_of()_1]] - `contains` [EXTRACTED]
- [[cell_size()]] - `contains` [EXTRACTED]
- [[cells.h]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[cstddef]] - `imports` [EXTRACTED]
- [[descend()]] - `contains` [EXTRACTED]
- [[levels_for()]] - `contains` [EXTRACTED]
- [[refill()_1]] - `contains` [EXTRACTED]
- [[sort_together()]] - `contains` [EXTRACTED]
- [[surface_cells()]] - `contains` [EXTRACTED]
- [[touches_any()]] - `contains` [EXTRACTED]
- [[utility]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_246