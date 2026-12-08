---
source_file: "docs/reports/FREEFORM.md"
type: "document"
community: "Community 286"
location: "L30"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_286
---

# Later the same day

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[FREEFORM_1|docs/reports/FREEFORM.md]] › Freeform faces (item 3, P5)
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

Open in VS Code: [docs/reports/FREEFORM.md:30](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/FREEFORM.md:30)
<!-- context:end -->

## Connections
- [[Freeform faces (item 3, P5)]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_286