---
source_file: "docs/reports/PHASE_1_5.md"
type: "document"
community: "Community 314"
location: "L55"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_314
---

# Marks 101 and 102: the three paths on the same parts

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[reportsPHASE_1_5|docs/reports/PHASE_1_5.md]] › Phase 1.5, steps #8 to #12 and #23 to #27: results › #8. Three ways to form the surface, side by side
> **Marks 101 and 102: the three paths on the same parts**
>
> `fg_surface_paths` (`bench/surface_paths.cpp`) asks one engine, on the GTX 1080, for the same
> part, camera and tolerance by each path, and judges every picture pixel by pixel against rays that
> the float64 reference follows (`query::ray_cast`). The triangles and the points are drawn into the
> same pixels as the page draws them: the nearest triangle under the middle of a pixel, and for a
> point its piece: the flat disc of its footprint, lying in the surface, cut at the lines where its
> face ends (mark 142). Until later on 2026-12-11 a point was drawn as a round dot that
> faces the eye, 1.6 footprints across and at least two pixels wide. The bench still draws those
> too, as "round dots", so that the two can be compared. All numbers of this section are from the
> runs made after that change.
>
> What a pixel is counted as, where the reference's ray is certain:
>
> - **open**: the ray meets the part and the path shows nothing (material drawn open);
> - **closed**: the ray meets nothing and the path shows the part (a gap drawn closed);
> - **astray**: the shown point is farther from the surface than the path states;
> - **through**: the shown point lies behind the first wall.
>
> A turn of the camera costs the triangles and the points no request to the engine: the page draws
> what it holds again. Only the direct view asks for a new picture.
>
> **Conditions.** i7-8700K with 4 threads, GTX 1080, through `tools/gentle.ps1`, on 2026-12-11.
> Orthographic pictures of 160 x 120 pixels. The triangles and the direct view are asked for a
> tolerance of the part's diagonal over 4,000, the points one pixel apart. The GPU may answer with
> an allowance of 0.001 mm.
>
> **The plate: a hole of 10 mm dragged across the edge of a plate of 60 x 40 x 6**, a design, in
> seven steps until it has broken out. Tolerance 0.018 mm, points 0.633 mm apart.
>
> | | Triangles | Direct (plan A) | Points (plan B) |
> |---|---|---|---|
> | First picture | 0.059 s, 2,544 triangles | 0.013 s (cells 0.004 s, rays 0.008 s) | 0.024 s, 15,224 points |
> | From an edit to the picture, mean of 7 steps | 0.039 s | 0.013 s | 0.015 s refilled (0.025 s from nothing) |
> | A turn of the camera, mean of 4 | no request | 0.009 s | no request |
> | Points of the field asked for the first picture | 28,944 | 28,566 | 128,940 |
> | What the page holds | 0.07 MB | 0.46 MB a picture | 0.83 MB |
> | Wrong pixels in 12 pictures of 19,200 pixels: open | 0 | 0 | 1, in each of two pictures |
> | closed | 1, in one picture | 0 | 0. As round dots: 160 to 287 a picture |
> | astray | 0 | 0 | 0 |
> | through | 0 | 0 | 0 to 2 a picture, 20 in all |
>
> The edit itself took 0.0001 s in the engine. The refill made 400 to 1,612 of about 15,000 cells
> again. Memory on the GPU: 0.0 MB of bricks, because a design is answered by its formula.
>
> **The price of the ends.** Before the pieces had ends the points took 0.011 s and 59,792 points of
> the field for the first picture, 0.005 s for a refill, and 0.60 MB on the page. With them: 0.024 s
> and 128,940 points, 0.015 s, and 0.83 MB.
>
> **The refilled cache against a new one, on the GPU.** In four of the seven steps the two are the
> same at every point. In the three steps where the hole has broken through the end of the plate,
> 84 points differ, each only in where an end of its piece lies, by at most 0.000021 mm. No point
> differs by more than the 0.001 mm the GPU is allowed. A kept witness keeps the ends it was given
> under the design before, and the GPU's answers for the same place differ in their last digits
> from one design to the next. On the processor the two caches are the same at every point (mark
> 100).
>
> **The spring: a public torsion spring with freeform faces** (BenchCAD,
> `t2med_torsion_spring_orig.step`), from the side and at 30 and 12 degrees to its axis. Tolerance
> 0.012 mm, points 0.413 mm apart.
>
> *… 54 more lines in the source.*

Open in VS Code: [docs/reports/PHASE_1_5.md:55](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/PHASE_1_5.md:55)
<!-- context:end -->

## Connections
- [[8. Three ways to form the surface, side by side_1]] - `contains` [EXTRACTED]
- [[ray_cast()]] - `references` [INFERRED]

#graphify/document #graphify/EXTRACTED #community/Community_314