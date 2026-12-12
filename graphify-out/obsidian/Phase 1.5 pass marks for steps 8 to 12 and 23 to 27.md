---
source_file: "docs/specs/PHASE_1_5.md"
type: "document"
community: "Community 350"
location: "L1"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_350
---

# Phase 1.5: pass marks for steps #8 to #12 and #23 to #27

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsPHASE_1_5|docs/specs/PHASE_1_5.md]]
> **Phase 1.5: pass marks for steps #8 to #12 and #23 to #27**
>
> The steps of Phase 1.5 ([[ROADMAP|ROADMAP.md]]). The owner gave the go for all ten on
> 2026-12-11, with the instruction to write the pass marks here before each step is built and to
> record what was measured in `reports/PHASE_1_5.md` (`DECISIONS.md`, U51). As for the last order
> (U42), this takes the place of confirming each step's marks one by one: the owner reviews them all
> at the end of the phase, before Phase 2. The marks of #23 and #24 were a draft in
> [[STEPS_23_24|STEPS_23_24.md]]. They are taken over here, with the choices made for its five
> open questions, each of which is the writer's and can be changed at the review.
>
> Marks are numbered on from 93, the last mark of Phase 1.
>
> Rules for every step:
>
> - The float64 reference on the processor comes first. An answer of the GPU must lie within its
>   stated bound of it.
> - **All three ways to form the surface stay** (`DECISIONS.md`, U41). Today's triangle path is not
>   overwritten, removed, deprecated or cut down: `include/fieldgeom/mesh/surface.h`,
>   `src/mesh/surface.cpp`, `fg view`, and the mesh path of `apps/service` and `apps/web`. Plan A and
>   Plan B are added beside it, and each can be chosen.
> - Measured and planned stay apart in every document. A number is written only when it was
>   measured, with its conditions.
> - No B-rep modelling kernel, no silent repair of ambiguous topology, none of the approaches of X1
>   to X8, and no `LICENSE` file (U39, U45). A11 stays open as it is.
> - At the end the whole suite runs with MSVC and with clang-cl, the format check runs, and the page
>   is tested and built.
>
> **#8. Three ways to form the surface, side by side**
>
> **What is built.** Beside today's triangles (`mesh::extract`):
>
> - **Plan A, direct field (`fieldgeom/view/direct.h`).** A picture for one camera, from the field
>   alone, with nothing kept between views. An occupancy grid is made once per model: a cell is
>   marked empty only when a range of the field proves that the field stays away from zero over the
>   whole cell. A ray skips empty cells and walks through the others in steps that the field proves
>   free. For a design of planes, boxes, spheres, cylinders and cones under union, intersection and
>   difference, the ray's spans are taken from the equations of the pieces. Every pixel says what it
>   is: no hit, a certified hit, or a hit that is not proven (a piece of the ray shorter than the
>   tolerance on which zero cannot be excluded).
> - **Plan B, surface witnesses (`fieldgeom/view/witness.h`).** A cache of points on the surface in
>   the part's own space. Each holds its position, its normal, the 64-bit record, its bound, its
>   status and its footprint. The page turns and cuts them without asking the engine. After an edit
>   only the cells that the boxes `AABB_old U AABB_new` of the changed pieces touch are filled again.
> - **A switch** in `fg::api::Engine`, `fg_service` and the page: triangles, direct field, surface
>   points. The same model, camera, cut and tolerance go to whichever is chosen.
> - **A bench** (`fg_bench surface-paths`) that runs all three on the same parts, cameras, edits
>   and tolerances, on the same GPU, and judges every picture against certified rays
>   (`query::ray_cast`).
>
> | Mark | What is measured | Pass |
> |---|---|---|
> | 94 | Today's path | `surface_golden_test` and every test of the mesh pass unchanged, and the files named above keep their path through `mesh::extract` |
> | 95 | Plan A misses no wall | On the test parts and views: pixels where the certified ray hits and Plan A shows no hit, and pixels where the certified ray misses and Plan A shows a certified hit. Both 0 |
> | 96 | Plan A's labels | Hits shown as certified whose point is farther from the surface than the stated bound: 0. A hit that is only "zero cannot be excluded" is labelled not proven |
> | 97 | Occupancy | A plate 0.01 mm thick inside one coarse cell is never skipped: every ray through it hits. A cell is cleared only by a proof from a range |
> | 98 | Plan B's points | Every witness lies on the surface within its stated bound, has the record the reference gives there and the reference's normal. Witnesses labelled certified where the reference says bound-only: 0 |
> | 99 | Plan B's coverage | Certified ray hits of the test views that have no witness within one footprint: 0. Measured from the field, not assumed |
> | 100 | Refill after an edit | After every step of a hole dragged across the edge of a plate, the cache refilled in the dirty boxes only equals a cache built from nothing for the new design: 0 witnesses differ. The share of cells refilled is reported |
> | 101 | Side by side | For the three paths on the same GPU: time from an edit to the picture on the dragged hole, time for a turn of the camera, memory on the GPU, and wrong pixels against certified rays, on the plate and on a spring with freeform faces seen at a grazing angle. Pass: all of it measured and reported with its conditions. No path has to win, and none is removed |
> | 102 | Gaps of the spring | Gaps between coils that a path draws closed, and material it draws open, counted against certified rays. Plan A's certified hits: 0 wrong. The rest is reported by label |
>
> *… 226 more lines in the source.*

Open in VS Code: [docs/specs/PHASE_1_5.md:1](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/PHASE_1_5.md:1)
<!-- context:end -->

## Connections
- [[10. Curvature and creases_1]] - `contains` [EXTRACTED]
- [[11. Relations between bodies, and DFM queries_1]] - `contains` [EXTRACTED]
- [[12. Sharp edges in export and utility meshes_1]] - `contains` [EXTRACTED]
- [[23. Round features recognised on an imported part_1]] - `contains` [EXTRACTED]
- [[24. Edits of a recognised feature as field operations, with undo_1]] - `contains` [EXTRACTED]
- [[25. The engine's controls in the viewer_1]] - `contains` [EXTRACTED]
- [[26. Warm re-evaluation in place_1]] - `contains` [EXTRACTED]
- [[27. Dirty, re-check needed_1]] - `contains` [EXTRACTED]
- [[8. Three ways to form the surface, side by side_1]] - `contains` [EXTRACTED]
- [[9. Scan read-outs by status, and coverage in both directions_1]] - `contains` [EXTRACTED]
- [[What was built otherwise than written here]] - `contains` [EXTRACTED]
- [[specsPHASE_1_5]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_350