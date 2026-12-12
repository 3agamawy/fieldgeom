---
source_file: "include/fieldgeom/mesh/surface.h"
type: "code"
community: "Community 185"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_185
---

# surface.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/mesh/surface.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/mesh/surface.h) · 85 lines

Recent commits:

- 2026-12-09 · `2d14c9c46` · Drawing: time each step, an honest bar, a picture on the way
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

> [!abstract]- Full source (85 lines)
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
> #include <functional>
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
> struct Surface;
>
> struct SurfaceOptions {
>   // How far the drawn surface may be from the true one, mm. 0: a four-thousandth of the diagonal
>   // of the shape's box, as for the curved edges that `fg view` draws.
>   double tolerance = 0.0;
>   // The octree stops growing at this many cells. The surface then says so.
>   std::uint32_t max_cells = 2'000'000;
>   // Given, it receives a picture after a round of a drawing that takes long enough to need one:
>   // the first after `first_picture` seconds or more, the next ones at least `picture_every` apart.
>   // The last round gives none: the finished surface follows. It does not depend on the pictures.
>   std::function<void(Surface)> on_round;
>   double first_picture = 1.0;
>   double picture_every = 3.0;
> };
>
> // Where the time of a drawing went, in seconds of the clock. Waiting for the field's answers is
> // counted in the step that asked, and once more on its own in `field`.
> struct SurfaceTimes {
>   double grow = 0.0;       // refining the octree until no cell can hide anything
>   double crossings = 0.0;  // where the surface crosses the edges of the cells
>   double corners = 0.0;    // a corner in each cell
>   double triangles = 0.0;  // making the triangles
>   double check = 0.0;      // probing them
>   double write = 0.0;      // writing them out and cutting them where faces meet
>   double field = 0.0;      // of all the above, waiting for the field
>   int rounds = 0;          // of checking and splitting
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
>   SurfaceTimes times;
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
- [[Surface_2]] - `contains` [EXTRACTED]
- [[SurfaceOptions]] - `contains` [EXTRACTED]
- [[SurfaceTimes]] - `contains` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[engine.h]] - `imports` [EXTRACTED]
- [[evaluator.h]] - `imports` [EXTRACTED]
- [[face_work.cpp]] - `imports` [EXTRACTED]
- [[faces.h]] - `imports` [EXTRACTED]
- [[functional]] - `imports` [EXTRACTED]
- [[job.h]] - `imports` [EXTRACTED]
- [[mesh_test.cpp]] - `imports` [EXTRACTED]
- [[program.h]] - `imports` [EXTRACTED]
- [[string_141]] - `imports` [EXTRACTED]
- [[surface.cpp]] - `imports` [EXTRACTED]
- [[surface_golden_test.cpp]] - `imports` [EXTRACTED]
- [[vec.h]] - `imports` [EXTRACTED]
- [[vector_155]] - `imports` [EXTRACTED]
- [[view.h]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_185