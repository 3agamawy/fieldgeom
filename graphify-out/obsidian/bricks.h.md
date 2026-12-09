---
source_file: "include/fieldgeom/brep/bricks.h"
type: "code"
community: "Community 284"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_284
---

# bricks.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/brep/bricks.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/bricks.h) · 80 lines

Recent commits:

- 2026-12-07 · `7bd63ef99` · bricks: several solids answered as one, and a second look in float64
- 2026-12-07 · `165e0bdd0` · bricks: far fewer points left over, and each says how far the surface is at least
- 2026-12-07 · `91951d363` · bricks: built level by level in small steps, on the processor or on the graphics card
- 2026-12-07 · `e0c3e662c` · bricks: one solid as float32 cells with a stated error, on the processor and on the graphics card

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// One imported solid cut into bricks (docs/ARCHITECTURE.md, sections 4.7 and 7.5): an octree whose
// cells each list the few faces, edges and corners that can be nearest to a point of the cell, in
// float32 and relative to the cell's own centre. It is a cache: the FaceSet stays the truth, and a
// point that float32 cannot answer within its bound is asked there.
```

> [!abstract]- Full source (80 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // One imported solid cut into bricks (docs/ARCHITECTURE.md, sections 4.7 and 7.5): an octree whose
> // cells each list the few faces, edges and corners that can be nearest to a point of the cell, in
> // float32 and relative to the cell's own centre. It is a cache: the FaceSet stays the truth, and a
> // point that float32 cannot answer within its bound is asked there.
> #pragma once
>
> #include <cstdint>
> #include <memory>
> #include <span>
> #include <vector>
>
> #include "fieldgeom/brep/brick_kernel.h"
> #include "fieldgeom/brep/brick_scene.h"
> #include "fieldgeom/brep/face_set.h"
> #include "fieldgeom/core/vec.h"
>
> namespace fg::brep {
>
> namespace brick {
> struct Tables;
> }
>
> struct BrickOptions {
>   double margin = 0.25;  // how far the cube reaches past the solid, as a part of its size
>   // No answer's bound is more than most_error + 3 allow: below 0.001 mm, the pass mark of step 4.
>   double most_error = 6.5e-4;  // the largest arithmetic error a cell may have, in mm
>   // Where the surface is far away a cell may have this error per mm of distance instead, if that is
>   // more. Float32 cannot keep 0.001 mm at any distance. 0: it has to.
>   double far_error = 0.0;
>   double allow = 1e-4;        // what a decision right beside a face's boundary may add, in mm
>   std::uint32_t entries = 8;  // a cell with more work than this is split,
>   double worth = 3e-5;        // if its share of the cube times its work is more than this
>   int deepest = 12;           // how often the cube may be halved, at most brick::kLevels
>   std::uint32_t cells = 16'000'000;  // a last limit: past it nothing is split
>   unsigned threads = 1;
> };
>
> // For scores of motions (brick_score.h): a cube that has room for the tool and its holder, and an
> // error that may grow with the distance, to 0.001 mm at 100 mm.
> inline BrickOptions motion_options() {
>   BrickOptions o;
>   o.margin = 1.0;
>   o.far_error = 1e-5;
>   return o;
> }
>
> struct Bricks {
>   std::vector<std::uint32_t> grid;
>   std::vector<std::uint32_t> nodes;
>   std::vector<brick::Cell> cells;
>   std::vector<float> words;
>   brick::View shape{};  // all but the four arrays
>   double slack = 0.0;   // the part of every bound that comes from the gaps of the file
>   std::shared_ptr<const FaceSet> set;
>   // For the second look (brick_fine.h). Null: there is none.
>   std::shared_ptr<const brick::Tables> tables;
>   std::shared_ptr<const brick::Fine> fine;
>
>   brick::View view() const;
>   std::size_t bytes() const;
> };
>
> // The solid as the builders read it (brick_tree.h). Null as for build_bricks().
> std::shared_ptr<const brick::Tables> brick_tables(const FaceSet& set, const BrickOptions& options);
>
> // Null when the solid has no field to cut up: it is not closed, or a face of it has no box.
> std::shared_ptr<const Bricks> build_bricks(std::shared_ptr<const FaceSet> set,
>                                            const BrickOptions& options = {});
>
> // Every point through the bricks, in float32 on the processor. Points the bricks cannot answer
> // are left with the state kAskReference.
> void evaluate(const Bricks& bricks, std::span<const Vec3> points, std::span<brick::Answer> out,
>               unsigned threads);
> // The same for several solids in their places, answered as one.
> void evaluate(std::span<const brick::Placed> solids, std::span<const Vec3> points,
>               std::span<brick::Answer> out, unsigned threads);
>
> }  // namespace fg::brep
> ```
<!-- context:end -->

## Connections
- [[BrickOptions]] - `contains` [EXTRACTED]
- [[Bricks]] - `contains` [EXTRACTED]
- [[Tables_1]] - `contains` [EXTRACTED]
- [[brick_engine.h]] - `imports` [EXTRACTED]
- [[brick_kernel.h]] - `imports` [EXTRACTED]
- [[brick_scene.h]] - `imports` [EXTRACTED]
- [[brick_score.h]] - `imports` [EXTRACTED]
- [[bricks_build.cpp]] - `imports` [EXTRACTED]
- [[bricks_test.cpp]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[face_set.h]] - `imports` [EXTRACTED]
- [[gpu_evaluator.cpp]] - `imports` [EXTRACTED]
- [[memory_6]] - `imports` [EXTRACTED]
- [[motion_options()]] - `contains` [EXTRACTED]
- [[patch_test.cpp]] - `imports` [EXTRACTED]
- [[simulator.h]] - `imports` [EXTRACTED]
- [[span_33]] - `imports` [EXTRACTED]
- [[speed_check.cpp]] - `imports` [EXTRACTED]
- [[vec.h]] - `imports` [EXTRACTED]
- [[vector_122]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_284