---
source_file: "include/fieldgeom/mesh/surface.h"
type: "code"
community: "Community 284"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_284
---

# surface.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/mesh/surface.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/mesh/surface.h) · 62 lines

Recent commits:

- 2026-12-06 · `fb17f2e1c` · mesh: the surface of a field as triangles, checked against the field

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// The surface of a field as triangles, for looking at it (docs/ARCHITECTURE.md, "Mesh
// extraction"). FOR DISPLAY ONLY: every measurement asks the field and never these triangles.
//
// Dual contouring on an octree. The octree is refined until no cell can hide a feature of the
// shape, the engine's evaluator finds where the surface crosses the cells' edges, and each cell
// gets one corner of the drawn surface, on the crease where two or three surfaces meet. Then the
// result is checked: every corner, every middle of a side and every centre of a triangle is
// probed, and cells around a point that is too far from the true surface are split again.
//
// What is left over is counted and said, never dropped in silence.
```

> [!abstract]- Full source (62 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // The surface of a field as triangles, for looking at it (docs/ARCHITECTURE.md, "Mesh
> // extraction"). FOR DISPLAY ONLY: every measurement asks the field and never these triangles.
> //
> // Dual contouring on an octree. The octree is refined until no cell can hide a feature of the
> // shape, the engine's evaluator finds where the surface crosses the cells' edges, and each cell
> // gets one corner of the drawn surface, on the crease where two or three surfaces meet. Then the
> // result is checked: every corner, every middle of a side and every centre of a triangle is
> // probed, and cells around a point that is too far from the true surface are split again.
> //
> // What is left over is counted and said, never dropped in silence.
> #pragma once
>
> #include <cstdint>
> #include <string>
> #include <vector>
>
> #include "fieldgeom/compile/program.h"
> #include "fieldgeom/core/job.h"
> #include "fieldgeom/core/vec.h"
> #include "fieldgeom/eval/evaluator.h"
>
> namespace fg::mesh {
>
> struct SurfaceOptions {
>   // How far the drawn surface may be from the true one, mm. 0: a four-thousandth of the diagonal
>   // of the shape's box, as for the curved edges that `fg view` draws.
>   double tolerance = 0.0;
>   // The octree stops growing at this many cells. The surface then says so.
>   std::uint32_t max_cells = 2'000'000;
> };
>
> struct Surface {
>   // One entry per corner. Where surfaces meet in a crease each has corners of its own there, so
>   // that light falls on both sides of the crease as it should.
>   std::vector<Vec3> points;
>   std::vector<Vec3> normals;             // unit vectors, out of the material
>   std::vector<std::uint32_t> patch;      // an index into `patches`
>   std::vector<eval::PatchId> patches;    // the surfaces that are drawn, each once
>   std::vector<std::uint32_t> triangles;  // three corners each, counter-clockwise from outside
>   // The last `suspect` triangles have a probed point that is not known to be within the
>   // tolerance.
>   std::uint64_t suspect = 0;
>
>   double tolerance = 0.0;      // the one that was used, mm
>   double smallest_cell = 0.0;  // mm. A wall or a gap thinner than this can be missing
>   std::uint64_t probed = 0;    // different points of the drawn surface that were probed
>   // The largest distance from a probed point to the true surface, as an upper bound, mm. Points
>   // for which the engine gives no upper bound are not in it, and are counted.
>   double farthest = 0.0;
>   std::uint64_t no_bound = 0;
>   std::uint64_t open = 0;  // places left out because the side of a point is not known
>   bool limited = false;    // the octree reached max_cells
>   std::string note;        // when there are no triangles: why
> };
>
> // Cancelled through `job`, it returns what has no triangles.
> Surface extract(const compile::Program& program, const eval::Evaluator& evaluator,
>                 const SurfaceOptions& options, JobContext& job);
>
> }  // namespace fg::mesh
> ```
<!-- context:end -->

## Connections
- [[Surface_1]] - `contains` [EXTRACTED]
- [[SurfaceOptions]] - `contains` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[engine.h]] - `imports` [EXTRACTED]
- [[evaluator.h]] - `imports` [EXTRACTED]
- [[faces.h]] - `imports` [EXTRACTED]
- [[job.h]] - `imports` [EXTRACTED]
- [[mesh_test.cpp]] - `imports` [EXTRACTED]
- [[program.h]] - `imports` [EXTRACTED]
- [[string_114]] - `imports` [EXTRACTED]
- [[surface.cpp]] - `imports` [EXTRACTED]
- [[vec.h]] - `imports` [EXTRACTED]
- [[vector_122]] - `imports` [EXTRACTED]
- [[view.h]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_284