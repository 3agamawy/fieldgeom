---
source_file: "include/fieldgeom/view/cells.h"
type: "code"
community: "Community 185"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_185
---

# cells.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/view/cells.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/view/cells.h) · 94 lines

Recent commits:

- 2026-12-11 · `e7fd5d6b8` · Phase 1.5: three surface paths, scan read-outs, curvature, making checks, round features and their edits

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// The cells of a grid that the surface of a field may pass through, found from the field alone
// (docs/specs/PHASE_1_5.md, step #8). Both new ways to form the surface start here: the direct
// view skips every cell that is not in the list, and the cache of surface points holds one point
// for every cell that is.
//
// How a cell is cleared. The field is asked at the middle of the cell. Its answer says that the
// surface is at least abs(value) - error_bound away from there, in every status that has a bound.
// When that is more than the distance from the middle to a corner, no point of the surface lies
// in the cell. Nothing else clears a cell: no sample count, no guess. A cell where the field has
// no bound cannot be cleared and is listed as open.
//
// The grid does not move with the shape: cell (i, j, k) is the cube from (i, j, k) * size to
// (i + 1, j + 1, k + 1) * size in world coordinates. So the cells of a shape before and after an
// edit can be compared one by one.
```

> [!abstract]- Full source (94 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // The cells of a grid that the surface of a field may pass through, found from the field alone
> // (docs/specs/PHASE_1_5.md, step #8). Both new ways to form the surface start here: the direct
> // view skips every cell that is not in the list, and the cache of surface points holds one point
> // for every cell that is.
> //
> // How a cell is cleared. The field is asked at the middle of the cell. Its answer says that the
> // surface is at least abs(value) - error_bound away from there, in every status that has a bound.
> // When that is more than the distance from the middle to a corner, no point of the surface lies
> // in the cell. Nothing else clears a cell: no sample count, no guess. A cell where the field has
> // no bound cannot be cleared and is listed as open.
> //
> // The grid does not move with the shape: cell (i, j, k) is the cube from (i, j, k) * size to
> // (i + 1, j + 1, k + 1) * size in world coordinates. So the cells of a shape before and after an
> // edit can be compared one by one.
> #pragma once
>
> #include <compare>
> #include <cstdint>
> #include <span>
> #include <string>
> #include <vector>
>
> #include "fieldgeom/compile/program.h"
> #include "fieldgeom/core/ivec.h"
> #include "fieldgeom/core/job.h"
> #include "fieldgeom/core/vec.h"
> #include "fieldgeom/eval/evaluator.h"
>
> namespace fg::view {
>
> struct Cell {
>   std::int32_t i = 0;
>   std::int32_t j = 0;
>   std::int32_t k = 0;
>   friend constexpr auto operator<=>(const Cell&, const Cell&) = default;
> };
>
> struct CellOptions {
>   // The side of a cell, mm. 0: the longest side of the shape's box, divided by 256.
>   double size = 0.0;
>   // Above 0: the field may be asked with this allowance (eval::EvalOptions::within_mm), which
>   // lets an engine with a GPU answer there. The bound it states is used as it is.
>   double within_mm = 0.0;
>   std::uint64_t most = 4'000'000;  // cells. A grid that would hold more is not made
>   // The coarsest cells the search starts from are 2^levels cells wide. 0: as many as the shape's
>   // box needs. A field that only gives bounds can clear a cell at one width and not at another,
>   // so two grids are compared only when they were made with the same number.
>   std::uint32_t levels = 0;
> };
>
> struct SurfaceCells {
>   double size = 0.0;               // the side of a cell, mm
>   std::uint32_t levels = 0;        // the search started from cells 2^levels cells wide
>   std::vector<Cell> cells;         // sorted. The surface passes through no cell that is not here
>   std::vector<std::uint8_t> open;  // one per cell. 1: the field has no bound there
>   std::uint64_t asked = 0;         // points the field was asked about
>   bool limited = false;            // more than CellOptions::most: there is no grid
>   std::string note;                // no grid: why
>
>   Vec3 middle(const Cell& c) const {
>     return {(c.i + 0.5) * size, (c.j + 0.5) * size, (c.k + 0.5) * size};
>   }
>   Box3 box(const Cell& c) const {
>     return {{c.i * size, c.j * size, c.k * size},
>             {(c.i + 1) * size, (c.j + 1) * size, (c.k + 1) * size}};
>   }
>   double half_diagonal() const;  // from the middle of a cell to a corner
> };
>
> // The side a cell gets for these options and this shape. 0: the shape has no end or no size.
> double cell_size(const compile::Program& program, const CellOptions& options);
>
> // Cancelled through `job`, it returns a grid without cells and says so in `note`.
> SurfaceCells surface_cells(const compile::Program& program, const eval::Evaluator& evaluator,
>                            const CellOptions& options, JobContext& job);
>
> // After an edit. The cells that touch one of the `dirty` boxes are dropped and found again from
> // the new field. All other cells are kept as they are. When the surface is the same outside the
> // boxes, the result is the grid that surface_cells() gives for the new field. Returns the cells
> // that were looked at again, at the finest size. False: the grid was limited or cancelled, and
> // `cells` is as it was.
> bool refill(SurfaceCells& cells, const compile::Program& program, const eval::Evaluator& evaluator,
>             std::span<const Box3> dirty, const CellOptions& options, JobContext& job,
>             std::vector<Cell>* looked_at = nullptr);
>
> // True when the two boxes share a point.
> constexpr bool touch(const Box3& a, const Box3& b) {
>   return a.lo.x <= b.hi.x && b.lo.x <= a.hi.x && a.lo.y <= b.hi.y && b.lo.y <= a.hi.y &&
>          a.lo.z <= b.hi.z && b.lo.z <= a.hi.z;
> }
>
> }  // namespace fg::view
> ```
<!-- context:end -->

## Connections
- [[Cell_1]] - `contains` [EXTRACTED]
- [[CellOptions]] - `contains` [EXTRACTED]
- [[SurfaceCells]] - `contains` [EXTRACTED]
- [[cells.cpp]] - `imports` [EXTRACTED]
- [[compare]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[direct.h]] - `imports` [EXTRACTED]
- [[evaluator.h]] - `imports` [EXTRACTED]
- [[export.cpp]] - `imports` [EXTRACTED]
- [[ivec.h]] - `imports` [EXTRACTED]
- [[job.h]] - `imports` [EXTRACTED]
- [[program.h]] - `imports` [EXTRACTED]
- [[span_45]] - `imports` [EXTRACTED]
- [[string_141]] - `imports` [EXTRACTED]
- [[touch()]] - `contains` [EXTRACTED]
- [[vec.h]] - `imports` [EXTRACTED]
- [[vector_155]] - `imports` [EXTRACTED]
- [[view_test.cpp]] - `imports` [EXTRACTED]
- [[witness.h]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_185