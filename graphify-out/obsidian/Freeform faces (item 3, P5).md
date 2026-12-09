---
source_file: "docs/reports/FREEFORM.md"
type: "document"
community: "Community 332"
location: "L1"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_332
---

# Freeform faces (item 3, P5)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[FREEFORM_1|docs/reports/FREEFORM.md]]
> **Freeform faces (item 3, P5)**
>
> Built on 2026-12-08, on the processor. Faces on B-spline surfaces, surfaces of revolution and
> surfaces of linear extrusion now have a distance, a side and an error bound like every other face.
> How it works: `ARCHITECTURE.md`, section 4.10.
>
> **The three marks**
>
> | Mark | Measured | Passed |
> |---|---|---|
> | No wrong answer against a slow brute-force check | 0 wrong in every check below, after two fixes: see "Springs that run through themselves" and "The top of a dome" | yes |
> | Stated error at most 0.001 mm | at most 0.00035 mm on the 89 sound BenchCAD files with freeform faces, 20,000 points each | yes |
> | Points where inside or outside cannot be told: from 10.5% to under 1% on the BenchCAD edit set | 5.0% at first. 0.20% (6,023 of 2,986,000) after the work under "Later the same day" | yes |
>
> **Why the third mark was not met at first.** I set it on a wrong reading: I had put all the open points down
> to freeform faces. (The 10.5% was also counted against the points compared. Against all points it
> is 9.5%.) By cause:
>
> | Cause | Files | Points before | Points now |
> |---|---|---|---|
> | Freeform faces, in sound solids | 89 | 1,362,830 | 6 |
> | Solids that are not closed as written | 62 | 1,240,000 | 1,239,993 |
> | Coil springs that run through themselves | 10 | 200,000 | 200,000 |
> | An edge on a hyperbola that the edge code refuses | 2 | 40,000 | 40,000 |
> | No freeform face, a few points each, not looked into | 35 | 499 | 499 |
>
> On the files this work is about, 6 of 1,780,000 points are left, each on the surface within its
> error bound. The rest needed decisions, not more freeform work: `OPEN_QUESTIONS.md`, A7 and A10.
>
> **Later the same day**
>
> You decided both, and they are built (`DECISIONS.md`, G44 to G48). All 1,493 files of the set were
> run before and after, 2,000 points each:
>
> | Files | Before | Now |
> |---|---|---|
> | 61 that were refused as not closed | no side at any point | a side at every point |
> | 10 coil springs that run through themselves | no side at any point | a side at every point |
> | 1 coil spring that Open CASCADE calls invalid too | no side | no side |
> | 2 with an edge on a hyperbola that the edge code refuses | no side | no side |
> | 1,419 others | | the same in every digit |
>
> The judge is the winding number of a fine mesh made with Open CASCADE, at 20,000 points a file, for
> every point farther from the surface than three times the mesh's own error:
>
> | Files | Points judged | Wrong | Widest certified bound |
> |---|---|---|---|
> | the 61 | 1,208,085 | 0 | 0.00008 mm (at 122,000 points) |
> | the 10 coils | 198,550 | 0 | 0.00071 mm |
>
> For the coils the winding number was counted as signed crossings along three directions that had to
> agree. At 3,000 points it was also worked out from solid angles, with the same result.
>
> The test on all 1,588 public files, the field at 4,000 points a file: certified 99.9% on BenchCAD
> (95.2% before). 0 disagreements with the count along rays at 3,429,061 points, wherever rays can
> count.
>
> Inside an overlap the distance is "at least this deep", and the status says bound-only: 169 of the
> 200,000 points. Solids that overlap like this are answered by the processor, never by the GPU.
>
>
> *… 57 more lines in the source.*

Open in VS Code: [docs/reports/FREEFORM.md:1](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/FREEFORM.md:1)
<!-- context:end -->

## Connections
- [[FREEFORM_1]] - `contains` [EXTRACTED]
- [[Later the same day]] - `contains` [EXTRACTED]
- [[Speed]] - `contains` [EXTRACTED]
- [[Springs that run through themselves]] - `contains` [EXTRACTED]
- [[The checks]] - `contains` [EXTRACTED]
- [[The three marks]] - `contains` [EXTRACTED]
- [[The top of a dome]] - `contains` [EXTRACTED]
- [[What is refused, with a reason]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_332