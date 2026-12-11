---
source_file: "docs/ROADMAP.md"
type: "document"
community: "Community 292"
location: "L391"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_292
---

# Phase 1.5: live surface without a mesh, inspection and DFM

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[ROADMAP|docs/ROADMAP.md]] › Roadmap: every phase and step of the plan
> **Phase 1.5: live surface without a mesh, inspection and DFM**
>
> Added on 2026-12-10. It sits between Gate 1 and Phase 2. All five of its steps are added steps.
>
> **#8. Zero-mesh live surface: Plan A against Plan B**
>
> - **Goes with:** P4.
> - **Planned / Roadmap (Modelled, not yet measured):** display meshes leave interactive viewing and
>   live edits. Two plans are measured against each other on the same GPU:
>   - **Plan A, direct field:** nothing is kept between views. Empty space is skipped with an
>     occupancy structure, and each view is evaluated from the field: exact ray spans for planes and
>     quadrics, and interval evaluation elsewhere.
>   - **Plan B, surface witnesses:** a cache in object space holds
>     `(position_3d, normal_3d, face_id, certitude/footprint)` for points of the surface. The page
>     turns and cuts them at once. After an edit `fg_service` refills only the boxes that changed,
>     `AABB_old U AABB_new`, and the regions that come into view.
>
>   Both are run on two cases: a hole dragged across the edge of a drilled plate until it breaks out
>   (time from the edit to the picture), and a freeform spring (gaps between coils seen at a grazing
>   angle).
> - **Implemented & Measured:** the picture is a triangle mesh that the engine draws from the field
>   and checks against it ([[docsDECISIONS|DECISIONS.md]], V1 to V4). A click is a ray through the
>   field itself: of 2,000 rays the worst lands 3.3e-8 mm off, and none goes through a wall
>   ([[reportsP4|reports/P4.md]], mark 44). What the mesh costs:
>   - 839 ms for the picture of a STEP part on the GPU, average of 8 designs, against 11 ms for Open
>     CASCADE, which lays triangles on the faces it knows ([[RACE|reports/RACE.md]]).
>   - Flat faces take 40 to 79% of the points asked and 45 to 82% of the triangles on four public
>     parts drawn on the processor ([[docsOPEN_QUESTIONS|OPEN_QUESTIONS.md]], A11).
>   - Through the viewer: outline after 0.76 to 0.82 s and solid after 2.94 to 3.05 s on three demo
>     parts (mark 50). For an assembly of 6,391 faces, 1.53 s to the solid and 1.62 s for a cut of
>     442,400 points ([[reportsP6|reports/P6.md]]).
>
>   A parameter can be changed from the command line (`--set`) and from Python, not in the viewer.
> - **How it would be checked (proposal):** edit-to-picture time on the drag. On the spring no gap is
>   closed or opened wrongly, judged against certified probes along the outline. Memory on the GPU.
>   The targets are set with the owner.
> - **Open (our note):** where Plan A is evaluated. In the engine, every view still has to reach the
>   page: colour alone is 0.50 GB a second at 1080p and 60 Hz, by the arithmetic of X1. In the page,
>   it would be a second evaluator in float32, which V1 decided against. The shootout has to settle
>   it.
> - **From the reading of 2026-12-10 (our notes,** [[refsREADING_LIST|refs/READING_LIST.md]]**):**
>   - Plan A has two ways to combine the leaves along a ray, and the shootout should try both. Ray
>     spans (Roth 1982, not read yet) need every crossing of every leaf, kept and ordered for each
>     ray. The single-hit method of Kensler 2006 asks each leaf only for its nearest hit beyond a
>     given distance and stores nothing. It is a different method, not a variant of spans. Its
>     condition is that every solid is closed and does not pass through itself: the 10 coil springs
>     of the P6 census do not meet it.
>   - The occupancy bits of Müller and others 2022 are estimates from random samples. Here a bit may
>     be cleared only when a range proves that the field stays away from zero over the whole cell.
>     Otherwise a thin wall can be skipped. Refilling only the boxes that an edit changed is not in
>     that paper. It is this step's own design and has no measured precedent.
>   - In the tracer of Knoll and others 2009 a hit is a piece of the ray, shorter than the tolerance,
>     that cannot exclude zero. That never misses a surface, and it is not a proof that one is there:
>     a narrow gap can be drawn closed. A hit found this way must not be shown as a certified one.
>     The spring case tests exactly this.
>   - For Plan B: drawing one splat per sample left pinholes in Mark and others 1997, and Huang and
>     others 2024 keep a disc seen edge-on alive with a blur on the screen. The coverage of the
>     witnesses has to be proven from the field, not assumed.
> - **Draws on:** Roth 1982, Kensler 2006, BRL-CAD, Keeter 2020, Hart 1996, Knoll 2009, Müller 2022,
>   Huang 2024 ([[REFERENCES_1|REFERENCES.md]]). Ruled out: warping depth images
>
> *… 63 more lines in the source.*

Open in VS Code: [docs/ROADMAP.md:391](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ROADMAP.md:391)
<!-- context:end -->

## Connections
- [[10. Principal curvature on the winning leaf, and crease checks by Face ID]] - `contains` [EXTRACTED]
- [[11. Relations between bodies, and DFM queries]] - `contains` [EXTRACTED]
- [[12. Dual contouring with sharp edges from Face IDs (for utility and export meshes only)]] - `contains` [EXTRACTED]
- [[8. Zero-mesh live surface Plan A against Plan B]] - `contains` [EXTRACTED]
- [[9. Scan read-outs by status, and coverage per face in both directions]] - `contains` [EXTRACTED]
- [[Roadmap every phase and step of the plan]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_292