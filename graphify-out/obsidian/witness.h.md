---
source_file: "include/fieldgeom/view/witness.h"
type: "code"
community: "Community 185"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_185
---

# witness.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/view/witness.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/view/witness.h) · 133 lines

Recent commits:

- 2026-12-11 · `e7fd5d6b8` · Phase 1.5: three surface paths, scan read-outs, curvature, making checks, round features and their edits

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// Plan B of step #8: a cache of points on the surface (docs/specs/PHASE_1_5.md, #8). Each point
// is a witness of the surface in the part's own space: where it is, which way the surface faces
// there, which face it belongs to, and how far it can be trusted. Whoever draws them can turn
// and cut the part without asking the engine again.
//
// One witness per cell of fieldgeom/view/cells.h. The middle of the cell is moved onto the
// surface along the field's gradient, and the point is kept only when the field confirms it:
// either the field certifies that the point is on the surface within the tolerance, or a point
// just outside and a point just inside prove that the surface passes between them.
//
// Coverage is proven, not assumed. The surface passes through no cell outside the list. Every
// point of the surface in a cell is no farther from that cell's witness than the witness's
// footprint, which is the half diagonal of the cell plus the way the witness moved from the
// middle. A cell that got no witness is listed as open: there, and only there, the cache may have
// a hole.
//
// What a witness stands for when it is drawn is its piece: the flat disc of its footprint that
// lies in the surface at the point (at a right angle to the normal). A disc that reaches over an
// edge of its face would show the face where it is not. So a witness near another face holds the
// straight lines at which its piece ends, up to two of them. They are found from the field: it
// is asked at eight places on the rim of the disc, and where it answers with another face, or
// with a surface that faces another way, the place between is halved until the end is known.
//
// A witness that sits on an edge takes the record and the normal of one of the faces that meet
// there: the one the field names a hair inside the material, or else a hair outside it. The
// gradient at the edge itself can point between the two faces, and a disc at a right angle to
// that would stand off both.
```

> [!abstract]- Full source (133 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // Plan B of step #8: a cache of points on the surface (docs/specs/PHASE_1_5.md, #8). Each point
> // is a witness of the surface in the part's own space: where it is, which way the surface faces
> // there, which face it belongs to, and how far it can be trusted. Whoever draws them can turn
> // and cut the part without asking the engine again.
> //
> // One witness per cell of fieldgeom/view/cells.h. The middle of the cell is moved onto the
> // surface along the field's gradient, and the point is kept only when the field confirms it:
> // either the field certifies that the point is on the surface within the tolerance, or a point
> // just outside and a point just inside prove that the surface passes between them.
> //
> // Coverage is proven, not assumed. The surface passes through no cell outside the list. Every
> // point of the surface in a cell is no farther from that cell's witness than the witness's
> // footprint, which is the half diagonal of the cell plus the way the witness moved from the
> // middle. A cell that got no witness is listed as open: there, and only there, the cache may have
> // a hole.
> //
> // What a witness stands for when it is drawn is its piece: the flat disc of its footprint that
> // lies in the surface at the point (at a right angle to the normal). A disc that reaches over an
> // edge of its face would show the face where it is not. So a witness near another face holds the
> // straight lines at which its piece ends, up to two of them. They are found from the field: it
> // is asked at eight places on the rim of the disc, and where it answers with another face, or
> // with a surface that faces another way, the place between is halved until the end is known.
> //
> // A witness that sits on an edge takes the record and the normal of one of the faces that meet
> // there: the one the field names a hair inside the material, or else a hair outside it. The
> // gradient at the edge itself can point between the two faces, and a disc at a right angle to
> // that would stand off both.
> #pragma once
>
> #include <array>
> #include <cstdint>
> #include <span>
> #include <string>
> #include <vector>
>
> #include "fieldgeom/compile/program.h"
> #include "fieldgeom/core/ivec.h"
> #include "fieldgeom/core/job.h"
> #include "fieldgeom/core/patch_id.h"
> #include "fieldgeom/core/vec.h"
> #include "fieldgeom/eval/evaluator.h"
> #include "fieldgeom/view/cells.h"
>
> namespace fg::view {
>
> // Where the piece of a witness ends: a straight line in the plane of its disc.
> struct End {
>   Vec3 along;       // of unit length, at a right angle to the normal, from the point to the line
>   double at = 0.0;  // the line is dot(x - point, along) = at, mm. Above 0, under the footprint
>   friend bool operator==(const End&, const End&) = default;
> };
>
> struct Witness {
>   Vec3 point;
>   Vec3 normal;          // out of the material, of unit length. On an edge: of `patch`
>   eval::PatchId patch;  // the 64-bit record of the face it lies on. On an edge: of one of them
>   // The face the field named at the point when the witness was made. `patch` is another one
>   // only on an edge. Which witnesses are asked for their ends goes by this one, so that a cache
>   // filled again after an edit asks the same witnesses as a new cache would.
>   eval::PatchId named;
>   double bound = 0.0;  // the surface is no farther from `point` than this, mm
>   eval::Status status = eval::Status::Unknown;  // of the field's answer at the point
>   double footprint = 0.0;  // every point of the surface in its cell is within this of it, mm
>   Cell cell;
>   std::array<End, 2> ends;  // of its piece, the nearest first
>   std::uint8_t ended = 0;   // how many of `ends` count. 0: the piece is the whole disc
>   friend bool operator==(const Witness&, const Witness&) = default;
> };
>
> // True when `x`, a point in the plane of the witness's disc, is on its piece: within the
> // footprint of the point and on its side of every end. Whoever draws a witness draws this.
> inline bool on_piece(const Witness& w, const Vec3& x) {
>   const Vec3 off = x - w.point;
>   if (dot(off, off) > w.footprint * w.footprint) return false;
>   for (std::uint8_t n = 0; n < w.ended; ++n) {
>     if (dot(off, w.ends[n].along) > w.ends[n].at) return false;
>   }
>   return true;
> }
>
> struct WitnessOptions {
>   double spacing = 0.0;            // the side of a cell, mm. 0: as CellOptions::size
>   double tolerance = 0.0;          // how far a witness may be from the surface, mm. 0: spacing / 64
>   double within_mm = 0.0;          // eval::EvalOptions::within_mm
>   std::uint64_t most = 4'000'000;  // cells
>   std::uint32_t levels = 0;        // CellOptions::levels
>   // Find where the piece of each point ends (Witness::ends), and let a witness on an edge take
>   // the face of one side. false: the points as the field names them, without ends, for a caller
>   // that counts or measures with the points and does not draw them: the field is asked less.
>   // A cache is filled again with the value it was made with.
>   bool pieces = true;
> };
>
> struct WitnessCache {
>   SurfaceCells cells;
>   std::vector<Witness> points;  // in the order of their cells
>   std::vector<Cell> open;       // cells without a witness, sorted
>   double tolerance = 0.0;       // the one that was used
>   std::uint64_t asked = 0;      // points the field was asked about, the cells' included
>   std::string note;             // no cache: why
> };
>
> // Cancelled through `job`, it returns a cache without points and says so in `note`.
> WitnessCache witnesses(const compile::Program& program, const eval::Evaluator& evaluator,
>                        const WitnessOptions& options, JobContext& job);
>
> // The boxes in which the surface of `after` can differ from that of `before`: for every piece
> // that is new, gone or changed, its box before and its box after, each grown by `margin`. A
> // piece that an edit adds or takes away (a plug in a hole, a cutter) dirties its own box only:
> // with such pieces taken for nothing the two programs must be the same expression. Any other
> // change of how the pieces are combined, or an offset above a changed piece, makes everything
> // dirty: then the one box holds both shapes.
> std::vector<Box3> dirty_boxes(const compile::Program& before, const compile::Program& after,
>                               double margin);
>
> struct Refilled {
>   bool done = false;          // false: cancelled or too many cells. The cache is as it was
>   std::uint64_t cells = 0;    // cells that were filled again
>   std::uint64_t dropped = 0;  // witnesses that were thrown away
>   std::uint64_t made = 0;     // witnesses that were made
>   std::uint64_t asked = 0;    // points the field was asked about for it
> };
>
> // After an edit: the witnesses of the cells that touch a dirty box are thrown away and made again
> // from the new field. Everything else is kept, but for the ends of a kept witness whose disc
> // reaches a dirty box, or that has a new neighbour of another face: those are found again.
> Refilled refill(WitnessCache& cache, const compile::Program& program,
>                 const eval::Evaluator& evaluator, std::span<const Box3> dirty,
>                 const WitnessOptions& options, JobContext& job);
>
> }  // namespace fg::view
> ```
<!-- context:end -->

## Connections
- [[Array_15]] - `imports` [EXTRACTED]
- [[End]] - `contains` [EXTRACTED]
- [[Refilled]] - `contains` [EXTRACTED]
- [[Witness]] - `contains` [EXTRACTED]
- [[WitnessCache]] - `contains` [EXTRACTED]
- [[WitnessOptions]] - `contains` [EXTRACTED]
- [[cells.h]] - `imports` [EXTRACTED]
- [[checks.h]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[dfm.h]] - `imports` [EXTRACTED]
- [[dfm_test.cpp]] - `imports` [EXTRACTED]
- [[edit_test.cpp]] - `imports` [EXTRACTED]
- [[engine.h]] - `imports` [EXTRACTED]
- [[evaluator.h]] - `imports` [EXTRACTED]
- [[ivec.h]] - `imports` [EXTRACTED]
- [[job.h]] - `imports` [EXTRACTED]
- [[on_piece()]] - `contains` [EXTRACTED]
- [[patch_id.h]] - `imports` [EXTRACTED]
- [[program.h]] - `imports` [EXTRACTED]
- [[scan_test.cpp]] - `imports` [EXTRACTED]
- [[span_51]] - `imports` [EXTRACTED]
- [[string_148]] - `imports` [EXTRACTED]
- [[surface_paths.cpp]] - `imports` [EXTRACTED]
- [[vec.h]] - `imports` [EXTRACTED]
- [[vector_167]] - `imports` [EXTRACTED]
- [[view_test.cpp]] - `imports` [EXTRACTED]
- [[witness.cpp]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_185