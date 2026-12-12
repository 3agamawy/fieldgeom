---
source_file: "docs/reports/PHASE_1_5.md"
type: "document"
community: "Community 314"
location: "L1"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_314
---

# Phase 1.5, steps #8 to #12 and #23 to #27: results

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[reportsPHASE_1_5|docs/reports/PHASE_1_5.md]]
> **Phase 1.5, steps #8 to #12 and #23 to #27: results**
>
> The marks are in [[specsPHASE_1_5|specs/PHASE_1_5.md]], numbers 94 to 141. Every number
> below was measured on the development computer (i7-8700K, GTX 1080), through `tools/gentle.ps1`,
> on 2026-12-11. The owner ordered the ten steps in one go that day and has not reviewed the marks
> yet (`DECISIONS.md`, U51): each "pass" below is against a mark the writer set.
>
> Everything in this report is **Implemented & Measured**. What is still planned for a step is under
> that step in [[ROADMAP|ROADMAP.md]], and what is open is at the end of this page.
>
> **#8. Three ways to form the surface, side by side**
>
> **Implemented & Measured.** The engine has three requests for a picture, and a client picks one
> for each (`api::SurfacePath`):
>
> - **the triangles**, `Engine::surface`: today's path, unchanged;
> - **plan A, the direct view**, `Engine::view_direct` (`view/direct.h`): one picture for one camera,
>   a ray a pixel, straight from the field. Nothing is kept between views except the list of coarse
>   cells that may hold surface;
> - **plan B, the kept points**, `Engine::witnesses` (`view/witness.h`): one point on the surface for
>   every cell of a grid, with its normal, its 64-bit record, its bound, its status and its
>   footprint. After an edit only the cells that touch a dirty box are made again.
>
> The service gives all three (`/surface`, `/direct`, `/witnesses`), and the page has a switch with
> three positions: triangles, direct, points.
>
> | # | Mark | Result |
> |---|---|---|
> | 94 | Today's path | **pass.** Nothing of `src/mesh/surface.cpp` or `mesh/surface.h` changed in this phase. `SurfaceGolden` and every test of the mesh pass unchanged in the whole suite (last section) |
> | 95 | Plan A misses no wall | **pass.** Seven parts (two plates with a hole, a block with a pocket, a cone and a pin, a ring, and `box.stp`, `cylinder_seam.stp`, `torus.stp`), four cameras each, one of them in perspective, 4,800 pixels a part: 0 pixels where the reference's ray certainly hits and plan A shows nothing, 0 where it certainly misses and plan A certifies a hit. The designs with closed …
> | 96 | Plan A's labels | **pass.** 0 certified hits farther from the surface than their stated bound, and 0 that stopped behind the reference's hit. On these parts every hit was certified: 0 not proven, 0 open. With spans the plate cost 1,922 points of the field for 916 hits, step by step 14,506 |
> | 97 | Occupancy | **pass.** A plate 0.01 mm thick inside one coarse cell: every ray through it hits, with spans and without |
> | 98 | Plan B's points | **pass.** Five parts, 13,096 to 24,056 points each: 0 off their stated bound, 0 with another record than the reference gives there, 0 with another normal, 0 labelled certified where the reference is not |
> | 99 | Plan B's coverage | **pass, with one thing to see.** 484 to 788 certified ray hits a part: 0 lie in a cell without a point unless the cache lists that cell as open. On one plate 2 of 575 hits lie in such open cells (56 of 13,320 cells are open: the field could not be pinned down there). The cache says so, and the count is printed |
> | 100 | Refill after an edit | **pass.** Seven steps of a hole dragged across the edge of a plate: after each, the refilled cache equals a cache made from nothing, 0 points differ, the ends of the pieces (mark 142) included. 392 to 1,136 of about 12,000 cells were made again (3.3% to 9.5%), with 8,592 to 20,804 points of the field against 128,874 to 143,778 for a new cache. Before the pieces had e …
> | 101 | Side by side | **measured, see below.** No path has to win and none is removed |
> | 102 | Gaps of the spring | **see below** |
> | 142 | Where a point's piece ends | **pass.** Written and built on 2026-12-11, after the owner saw frayed edges (U52, G83). A box of 40 x 30 x 20 and the plate with its hole of 10 mm, with points 1 mm and 0.37 mm apart, against the equations. Lines held: 1,472 on 10,416 witnesses and 3,904 on 64,160 (box), 2,008 on 11,992 and 5,316 on 87,212 (plate). In all four: **0 lines outside** the tolerance …
> | 143 | The points drawn by their pieces | **pass on the plate, not on the spring, see below.** Plate, 12 pictures: 22 wrong pixels, at most 3 in a picture where 1,624 to 5,476 meet the part, against 2,971 with round dots. Spring, 3 pictures: 188 to 265 gaps drawn closed where 792 to 1,066 pixels meet the part, against 457 to 565 with round dots. That is about a quarter, where the mark asks for un …
> | 144 | The cut in plan A | **pass** (G84). Three designs (plate, block, ring) and two imports (`box.stp`, `torus.stp`), each with two cuts through its middle from four cameras, 9,600 pixels a part, against certified rays through the part cut by the same plane. Certified on the surface and on the cut: 995 and 82, 1,238 and 305, 831 and 133, 1,311 and 264, 691 and 78. In all five: **0 missed, 0 mad …
> | 145 | The cut on the page | **pass.** The browser test, on `milled_part.shape.json` with the direct picture on, presses the cut along x: the page sends the cut with the camera, and the line under the picture reads 313 x 160 pixels, 3,290 on the part, 555 of them on the cut, all proven, 0.24 s (without the cut 5,869 on the part, 0.080 s). The cut switched off gives the picture without it. Every s …
>
> **Mark 100 on an imported part.** The mark names a design. An edit of an imported part was
> measured too (`plate_features.stp`, one hole resized from radius 3 to 4.5, points 1 mm apart): 2
> dirty boxes, 1,136 of 20,988 cells made again (5.4%), 18,685 points of the field against 305,555
> for a new cache. Both figures are about 3.6 times those of before the pieces (5,285 and 85,399),
> which is the price of finding the ends. The cells are those of a new cache. Of the 20,892 points,
> 0 are off their bound against the edited field, 0 are certified too much, and 0 have another
> record or another normal than the edited field gives there, counting 808 points that lie on an
> edge and took the face of one of its two sides (`DECISIONS.md`, G83). They are not the bits of a
> new cache: 19,980 points differ from it, by at most 1.3e-12 mm, because the
> edited field reaches the same faces through another expression. Found while testing: before the
> fix every cell of an edited import was made again (`DECISIONS.md`, G71).
>
> **Marks 101 and 102: the three paths on the same parts**
>
> `fg_surface_paths` (`bench/surface_paths.cpp`) asks one engine, on the GTX 1080, for the same
> part, camera and tolerance by each path, and judges every picture pixel by pixel against rays that
> the float64 reference follows (`query::ray_cast`). The triangles and the points are drawn into the
> same pixels as the page draws them: the nearest triangle under the middle of a pixel, and for a
>
> *… 324 more lines in the source.*

Open in VS Code: [docs/reports/PHASE_1_5.md:1](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/PHASE_1_5.md:1)
<!-- context:end -->

## Connections
- [[10. Curvature and creases_1]] - `contains` [EXTRACTED]
- [[11. Relations between bodies, and DFM queries_1]] - `contains` [EXTRACTED]
- [[12. Sharp edges in export and utility meshes_1]] - `contains` [EXTRACTED]
- [[23. Round features recognised on an imported part]] - `contains` [EXTRACTED]
- [[24. Edits of a recognised feature as field operations, with undo_1]] - `contains` [EXTRACTED]
- [[25. The engine's controls in the viewer_1]] - `contains` [EXTRACTED]
- [[26. Warm re-evaluation in place_1]] - `contains` [EXTRACTED]
- [[27. Dirty, re-check needed_1]] - `contains` [EXTRACTED]
- [[8. Three ways to form the surface, side by side_1]] - `contains` [EXTRACTED]
- [[9. Scan read-outs by status, and coverage in both directions_1]] - `contains` [EXTRACTED]
- [[Both compilers, the format check and Linux]] - `contains` [EXTRACTED]
- [[Every file changed or added in this phase]] - `contains` [EXTRACTED]
- [[What waits for the owner]] - `contains` [EXTRACTED]
- [[reportsPHASE_1_5]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_314