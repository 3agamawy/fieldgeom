---
source_file: "docs/reports/PHASE_2_M1.md"
type: "document"
community: "Community 136"
location: "L143"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_136
---

# Faults found on the way

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[reportsPHASE_2_M1|docs/reports/PHASE_2_M1.md]] › Phase 2, milestone 1: C1 and steps #31, #32 and #33: results
> **Faults found on the way**
>
> Each was found by a test of this milestone before anything was reported, and each is mended.
>
> - **A wild lower end on slanted moves.** The sampling came back to places one rounding apart,
>   and a chord through two such samples has any slope. A sample within 2% of the bracket of an
>   earlier one is now reused (`DECISIONS.md`, G87).
> - **Level moves were not seen as level.** The difference of two equal heights, taken as
>   intervals, is not exactly zero, so every level move took the sampled path and the cusp test did
>   not end in ten minutes. The difference is now taken exactly (G88). The test takes 1.1 s.
> - **The height search had no floor.** A box that holds the surface is never all material, so
>   nothing raised the floor, and the search split boxes down to 1e-15 mm. A point on a box's floor
>   that is certainly inside now raises it (G94).
> - **A tool with more than 4,096 stages would have wrapped its face number.** The compiler
>   allowed 262,144. It refuses more than 4,096 now. No test tool has more than two stages.
>

Open in VS Code: [docs/reports/PHASE_2_M1.md:143](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/PHASE_2_M1.md:143)
<!-- context:end -->

## Connections
- [[Phase 2, milestone 1 C1 and steps 31, 32 and 33 results]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_136