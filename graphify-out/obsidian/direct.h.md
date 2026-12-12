---
source_file: "include/fieldgeom/view/direct.h"
type: "code"
community: "Community 185"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_185
---

# direct.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/view/direct.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/view/direct.h) · 130 lines

Recent commits:

- 2026-12-11 · `e7fd5d6b8` · Phase 1.5: three surface paths, scan read-outs, curvature, making checks, round features and their edits

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// Plan A of step #8: a picture straight from the field (docs/specs/PHASE_1_5.md, #8). Nothing is
// kept from one view to the next. For every pixel a ray is followed through the field until it
// meets the surface, and the answer says how sure it is.
//
// Three things keep this honest:
//
//   Empty space is skipped only where it is proven empty. The cells of fieldgeom/view/cells.h are
//   put into a coarse grid, and a ray walks only through its full cells.
//
//   A step is as long as the field says is free. At a point the field gives a distance that the
//   surface certainly keeps, and the ray moves on by that much. So no wall is stepped over.
//
//   A hit is certified only by a proof. Either two points of the ray less than the tolerance
//   apart lie one certainly outside and one certainly inside, or the field certifies that the
//   point is within the tolerance of the surface. A place where zero cannot be excluded and
//   neither proof is found is a hit that is "not proven", and is never drawn as a certified one.
//
// For a design of planes, spheres, boxes, cylinders, capsules and cones under union, intersection
// and difference the place where a ray enters the material is taken from the equations of the
// pieces (the spans of a ray). The field then has to confirm it with the same proof. A ray whose
// spans are a close call is followed step by step like any other.
//
// A picture can be asked with a cut: a plane, and the side of it that is taken away. A ray then
// starts where it enters the side that is kept and ends where it leaves it. Where the field
// proves that the ray starts in the material, the pixel shows the cut itself, at the plane.
```

> [!abstract]- Full source (130 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // Plan A of step #8: a picture straight from the field (docs/specs/PHASE_1_5.md, #8). Nothing is
> // kept from one view to the next. For every pixel a ray is followed through the field until it
> // meets the surface, and the answer says how sure it is.
> //
> // Three things keep this honest:
> //
> //   Empty space is skipped only where it is proven empty. The cells of fieldgeom/view/cells.h are
> //   put into a coarse grid, and a ray walks only through its full cells.
> //
> //   A step is as long as the field says is free. At a point the field gives a distance that the
> //   surface certainly keeps, and the ray moves on by that much. So no wall is stepped over.
> //
> //   A hit is certified only by a proof. Either two points of the ray less than the tolerance
> //   apart lie one certainly outside and one certainly inside, or the field certifies that the
> //   point is within the tolerance of the surface. A place where zero cannot be excluded and
> //   neither proof is found is a hit that is "not proven", and is never drawn as a certified one.
> //
> // For a design of planes, spheres, boxes, cylinders, capsules and cones under union, intersection
> // and difference the place where a ray enters the material is taken from the equations of the
> // pieces (the spans of a ray). The field then has to confirm it with the same proof. A ray whose
> // spans are a close call is followed step by step like any other.
> //
> // A picture can be asked with a cut: a plane, and the side of it that is taken away. A ray then
> // starts where it enters the side that is kept and ends where it leaves it. Where the field
> // proves that the ray starts in the material, the pixel shows the cut itself, at the plane.
> #pragma once
>
> #include <cstdint>
> #include <limits>
> #include <optional>
> #include <string>
> #include <vector>
>
> #include "fieldgeom/compile/program.h"
> #include "fieldgeom/core/ivec.h"
> #include "fieldgeom/core/job.h"
> #include "fieldgeom/core/vec.h"
> #include "fieldgeom/eval/evaluator.h"
> #include "fieldgeom/view/camera.h"
> #include "fieldgeom/view/cells.h"
>
> namespace fg::view {
>
> // The coarse grid a ray walks through. A cell that is not full holds no point of the surface.
> struct Occupancy {
>   double side = 0.0;  // of a coarse cell, mm
>   Cell first;         // the coarse cell at the corner of the grid
>   std::uint32_t nx = 0;
>   std::uint32_t ny = 0;
>   std::uint32_t nz = 0;
>   std::vector<std::uint8_t> full;  // nx * ny * nz, x fastest
>   std::uint64_t cells = 0;         // of them full
>   bool any_open = false;           // a cell where the field has no bound is in it
>
>   bool at(std::int32_t i, std::int32_t j, std::int32_t k) const {
>     const std::int64_t a = std::int64_t{i} - first.i;
>     const std::int64_t b = std::int64_t{j} - first.j;
>     const std::int64_t c = std::int64_t{k} - first.k;
>     if (a < 0 || b < 0 || c < 0 || a >= nx || b >= ny || c >= nz) return false;
>     return full[static_cast<std::size_t>((c * ny + b) * nx + a)] != 0;
>   }
> };
>
> // Puts the cells into a grid of at most `most_a_side` coarse cells along its longest side.
> Occupancy occupancy(const SurfaceCells& cells, std::uint32_t most_a_side = 96);
>
> enum class Hit : std::uint8_t {
>   None,       // the ray meets no surface
>   Certified,  // it does, and that is proven
>   NotProven,  // zero cannot be excluded here, and no proof was found either way
>   Open,       // the field has no bound here, or the ray ran out of steps: nothing is claimed
>   Cut,        // the ray enters the kept side of the cut in the material, and that is proven
> };
> const char* to_string(Hit h) noexcept;
>
> // A flat cut through the shape, for one picture. What lies on the side the normal points to is
> // taken away: the picture is of the points x of the shape with dot(normal, x) <= offset.
> struct CutPlane {
>   Vec3 normal;  // of unit length
>   double offset = 0.0;
> };
>
> struct DirectOptions {
>   // How long the piece of a ray may be on which the surface is pinned down, mm. 0: a
>   // four-thousandth of the diagonal of the shape's box, as for the triangles.
>   double tolerance = 0.0;
>   double within_mm = 0.0;  // eval::EvalOptions::within_mm, for an engine with a GPU
>   bool spans = true;       // take the entry of a ray from the equations where the design allows
>   std::uint32_t most_steps = 2000;  // per ray. Beyond: Hit::Open
>   std::optional<CutPlane> cut;      // none: the whole shape
> };
>
> inline constexpr std::uint32_t kNoPatch = std::numeric_limits<std::uint32_t>::max();
>
> struct DirectView {
>   std::uint32_t width = 0;
>   std::uint32_t rows = 0;
>   // One entry per pixel, row after row from the top.
>   std::vector<Hit> hit;
>   std::vector<double> t;             // how far along its ray, mm. Meaningless for Hit::None
>   std::vector<double> within;        // the surface is no farther from the point than this, mm
>   std::vector<Vec3> normal;          // out of the material. Hit::Cut: the normal of the cut
>   std::vector<std::uint32_t> patch;  // an index into `patches`, or kNoPatch
>   std::vector<eval::PatchId> patches;
>   double tolerance = 0.0;  // the one that was used
>   // What it took.
>   std::uint64_t skipped = 0;   // rays that pass through no full cell: the field was not asked
>   std::uint64_t cleared = 0;   // rays that meet nothing by the equations of the pieces
>   std::uint64_t by_spans = 0;  // hits whose place came from the equations
>   std::uint64_t by_steps = 0;  // hits found step by step
>   std::uint64_t on_cut = 0;    // pixels of Hit::Cut
>   std::uint64_t away = 0;      // rays that run on the side the cut takes away only
>   std::uint64_t asked = 0;     // points the field was asked about
>   std::uint32_t rounds = 0;    // batches of points
>   bool spans_used = false;     // the design allows spans
>   std::string note;            // no picture: why
> };
>
> // True when every piece of the program has a ray span in closed form and nothing but union,
> // intersection and difference combines them.
> bool has_spans(const compile::Program& program);
>
> // Cancelled through `job`, it returns a picture without pixels.
> DirectView direct_view(const compile::Program& program, const eval::Evaluator& evaluator,
>                        const Occupancy& occupancy, const Camera& camera,
>                        const DirectOptions& options, JobContext& job);
>
> }  // namespace fg::view
> ```
<!-- context:end -->

## Connections
- [[CutPlane]] - `contains` [EXTRACTED]
- [[DirectOptions]] - `contains` [EXTRACTED]
- [[DirectView]] - `contains` [EXTRACTED]
- [[Hit_1]] - `contains` [EXTRACTED]
- [[Occupancy]] - `contains` [EXTRACTED]
- [[camera.h]] - `imports` [EXTRACTED]
- [[cells.h]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[direct.cpp]] - `imports` [EXTRACTED]
- [[engine.h]] - `imports` [EXTRACTED]
- [[evaluator.h]] - `imports` [EXTRACTED]
- [[ivec.h]] - `imports` [EXTRACTED]
- [[job.h]] - `imports` [EXTRACTED]
- [[limits_2]] - `imports` [EXTRACTED]
- [[optional_6]] - `imports` [EXTRACTED]
- [[program.h]] - `imports` [EXTRACTED]
- [[string_148]] - `imports` [EXTRACTED]
- [[surface_paths.cpp]] - `imports` [EXTRACTED]
- [[vec.h]] - `imports` [EXTRACTED]
- [[vector_167]] - `imports` [EXTRACTED]
- [[view_test.cpp]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_185