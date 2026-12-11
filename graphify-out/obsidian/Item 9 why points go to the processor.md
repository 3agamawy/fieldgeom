---
source_file: "docs/reports/VIEWER_FIXES.md"
type: "document"
community: "Community 348"
location: "L85"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_348
---

# Item 9: why points go to the processor

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[reportsVIEWER_FIXES|docs/reports/VIEWER_FIXES.md]] › The eleven fixes from the test of the web viewer
> **Item 9: why points go to the processor**
>
> Before, the service said how many points the card left to the processor, not why. Now each is
> counted under one reason (`GpuUse::left_by`, `left_by` and `asking` in the service's answer): the
> bricks' own seven (outside their cube, no list, nothing answers, a face that is not evaluated is
> near, a box float32 cannot answer is near, a trim cannot be told, no side), and "unknown",
> "answered with a bound wider than allowed", "exact answers asked for" and "the card failed or its
> part of space did not go there". Drawings of the public parts, final build, card:
>
> | Part | Points asked | Left to the processor | Why | Processor's time for them |
> |---|---|---|---|---|
> | Exact | 563,079 | 0 | | 0 s |
> | Freeform | 848,343 | 832 (0.098%) | no side 823, a box is near 9 | 0.122 s of the field's 0.234 s |
> | Test assembly (`tests/data/step/assembly_nauo.stp`) | 866,714 | 68,155 (7.9%) | outside the bricks' cube, all of them | 1.81 s of the field's 1.96 s; time to the solid 5.47 s |
>
> The assembly's left points lie outside the cube its bricks were built over, and they take 92% of the
> field's time. Why the drawing asks there for this file was not found tonight. The plan names no fix
> for this reason, so it stays with the processor; whether the bricks should cover more is a question
> for the owner.
>
> The largest reason is "no side", which is neither of the two the plan names for a fix on the GPU
> (a freeform piece not proven, near a seam). So the rule "otherwise batch them and answer them on
> all allowed processors" applies, and it holds already: each question of the drawing sends all its
> left points to the processor at once, over the 8 allowed threads, shared a few at a time since
> item 8. On the 11 trial families (`docs/specs/FREEFORM_GPU.md`, result of 2026-12-09) the largest
> reasons are "a box is near" and, on the twisted drill, "a trim cannot be told"; marks F1 to F5 and
> F7 pass there, F6 was not measured.
>

Open in VS Code: [docs/reports/VIEWER_FIXES.md:85](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/VIEWER_FIXES.md:85)
<!-- context:end -->

## Connections
- [[The eleven fixes from the test of the web viewer]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_348