---
source_file: "docs/reports/PHASE_2_M1.md"
type: "document"
community: "Community 136"
location: "L211"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_136
---

# What is not built

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[reportsPHASE_2_M1|docs/reports/PHASE_2_M1.md]] › Phase 2, milestone 1: C1 and steps #31, #32 and #33: results
> **What is not built**
>
> Said here so that nothing above is read as more than it is.
>
> - **No sweep runs on the GPU.** Everything above is float64 on the processor. The mark of 50 nm
>   for the float32 path is set with C2.
> - **The layer for limits is not under the GPU and not in the service.** Its tests use a stand-in.
> - **Only straight moves.** No arcs, no G-code, no playback, no deviation map, no flags: C3.
> - **Leaving moves out looks at the box of every move.** It changes no bit, and it does not scale
>   to 500,000 moves: the index is C2.
> - **In the air, where two cuts meet or a ridge is nearest, the answer is a lower bound.** Exact
>   distances there are step #19, in Phase 3.
> - **No closest point is given for a point in the material.**
> - **Stages are cylinders with a rounded lower corner.** Tapers and barrels come with #15. The
>   centre of a flat end that does not cut is not a zone of its own yet.
> - **A `Sweep` cannot be saved in a shape file.** The file format is frozen at version 1, and what
>   a cut looks like in a file belongs to the toolpath format (B10).
> - **Two cuts that are the same tool along the same moves are one sweep**, and a record of their
>   surface names the first of them.
> - **Nothing of this milestone had run on Linux when this report was written**: it was not
>   pushed yet. The page was not
>   touched, so its tests were not run again.
>

Open in VS Code: [docs/reports/PHASE_2_M1.md:211](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/PHASE_2_M1.md:211)
<!-- context:end -->

## Connections
- [[Phase 2, milestone 1 C1 and steps 31, 32 and 33 results]] - `contains` [EXTRACTED]
- [[Sweep]] - `references` [INFERRED]

#graphify/document #graphify/EXTRACTED #community/Community_136