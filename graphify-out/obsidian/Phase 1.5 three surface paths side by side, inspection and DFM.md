---
source_file: "docs/ROADMAP.md"
type: "document"
community: "Community 311"
location: "L490"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_311
---

# Phase 1.5: three surface paths side by side, inspection and DFM

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[ROADMAP|docs/ROADMAP.md]] › Roadmap: every phase and step of the plan
> **Phase 1.5: three surface paths side by side, inspection and DFM**
>
> Added on 2026-12-10. It sits between Gate 1 and Phase 2. All ten of its steps are added steps:
> #8 to #12 on 2026-12-10, and #23 to #27 on 2026-12-11 ([[docsDECISIONS|DECISIONS.md]], U47 and U49).
>
> **Implemented & Measured, 2026-12-11.** The owner ordered all ten steps on 2026-12-11 ([[docsDECISIONS|DECISIONS.md]], U51),
> and all ten are built and measured: [[reportsPHASE_1_5|reports/PHASE_1_5.md]]. The pass marks, 94 to 141, are in [[specsPHASE_1_5|specs/PHASE_1_5.md]]. The writer wrote
> them before each step, as the order asks, and the owner has not reviewed them yet: every "pass"
> below is against a mark the writer set. Nothing of this phase has run on Linux yet. What is still
> **Planned / Roadmap (Modelled, not yet measured)** is named under each step.
>
> **#8. Three surface paths side by side: today's triangles, Plan A and Plan B**
>
> - **Goes with:** P4.
> - **All three paths are kept** ([[docsDECISIONS|DECISIONS.md]], U41). Step #8 is a measurement
>   before it is a choice. Nothing of today's path is removed, replaced or cut down for it:
>   `include/fieldgeom/mesh/surface.h`, `src/mesh/surface.cpp`, `fg view`, `apps/service` and the
>   surface path of `apps/web` stay as they are, so that the three can be run on identical parts,
>   turns of the camera, parameter edits and error tolerances.
>   - **Current surface path (Built & Measured):** a triangle surface derived from the field and
>     checked against it (`src/mesh/surface.cpp`), drawn from a cache. Its figures are below.
> - **Planned / Roadmap (Modelled, not yet measured):**
>   - **The choice.** Which path the page starts with, and the targets for the time from an edit to
>     the picture and for memory, are set with the owner. Nothing is chosen, and no path is removed.
>   - **Plan A with the page's hidden faces.** The direct picture does not follow them yet. The
>     page says so and offers the other two paths for that. It follows the cut since 2026-12-11
>     (marks 144 and 145, below).
>   - **Pieces of plan B that bend with the surface.** A point is drawn as a flat piece. On a wire
>     about as thin as the points are apart the flat pieces stand off the surface and draw gaps
>     closed (mark 143, below). A piece of second order is not built.
>   - **Refill where a region comes into view.** Plan B's cache holds points for the whole part,
>     so a turn of the camera shows nothing that is missing and needs no request. A cache of only
>     what is seen, refilled as the view moves, is not built.
>   - **The single-hit method of Kensler 2006** as a second way to combine the leaves along a ray.
>     Built are ray spans from the equations of the pieces, and steps that the field proves free.
>   - **The benchmark with perspective cameras, larger pictures and another GPU.** It ran with
>     orthographic cameras on the GTX 1080 here.
> - **Implemented & Measured, since 2026-12-11** ([[reportsPHASE_1_5|reports/PHASE_1_5.md]], marks 94 to 102 and 142 to 145; module `view`; [[docsDECISIONS|DECISIONS.md]], G68 to
>   G71, G83 and G84). Two more ways to form the surface are built beside the triangles. Each is a request of
>   the engine (`Engine::view_direct`, `Engine::witnesses`), a request of the service (`/direct`,
>   `/witnesses`) and a position of the page's switch: triangles, direct, points.
>   - **Plan A, direct field:** nothing is kept between views except the list of coarse cells that
>     may hold surface. A cell is cleared only when the field's answer at its middle, with its
>     bound, proves that no surface is in it. A ray skips the cleared cells. Where a design is made
>     of planes, balls, boxes, cylinders, capsules and cones, the place a ray enters comes from
>     their equations, and the field confirms it. Elsewhere the ray moves in steps that the field
>     proves free. Every pixel says what it knows: certified, not proven, open, or nothing.
>   - **Plan B, surface witnesses:** a cache of 3D surface points in object space, one for every
>     cell that may hold surface. Each point holds its position, its normal, the provenance record
>     of step #1 (`PatchId`), its bound and status, its footprint, and up to two straight lines at
>     which its piece of the surface ends (below). The page turns and cuts them at once. After an edit only the cells that the boxes of the changed pieces touch,
>     `AABB_old U AABB_new`, are filled again.
>   - **Plan A on the test parts** (marks 95 to 97): seven parts, four cameras each, one of them in
>     perspective, 4,800 pixels a part. 0 pixels where the reference's ray certainly hits and plan
>     A shows nothing, 0 where it certainly misses and plan A certifies a hit, 0 certified hits
>     farther from the surface than their bound. A plate 0.01 mm thick inside one coarse cell is
>     hit by every ray through it.
>   - **Plan B on the test parts** (marks 98 and 99): five parts, 13,096 to 24,056 points each. 0
>     points off their bound, 0 with another record or another normal than the reference gives
>     there. On one plate 2 of 575 certified ray hits lie in cells that the cache lists as open: 56
>
> *… 405 more lines in the source.*

Open in VS Code: [docs/ROADMAP.md:490](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ROADMAP.md:490)
<!-- context:end -->

## Connections
- [[10. Principal curvature on the winning leaf, and crease checks by Face ID]] - `contains` [EXTRACTED]
- [[11. Relations between bodies, and DFM queries_2]] - `contains` [EXTRACTED]
- [[12. Dual contouring with sharp edges from Face IDs (for utility and export meshes only)]] - `contains` [EXTRACTED]
- [[23. Round features recognised on an imported part holes, bores and cones]] - `contains` [EXTRACTED]
- [[24. Edits of a recognised feature as field operations, with undo resize, move, remove]] - `contains` [EXTRACTED]
- [[25. Viewer and service surface for the engine controls that exist]] - `contains` [EXTRACTED]
- [[26. Warm re-evaluation in place when a parameter changes]] - `contains` [EXTRACTED]
- [[27. A dirty, re-check needed mark on earlier results after an edit]] - `contains` [EXTRACTED]
- [[8. Three surface paths side by side today's triangles, Plan A and Plan B]] - `contains` [EXTRACTED]
- [[9. Scan read-outs by status, and coverage per face in both directions]] - `contains` [EXTRACTED]
- [[Roadmap every phase and step of the plan]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_311