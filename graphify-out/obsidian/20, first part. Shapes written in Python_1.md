---
source_file: "docs/ROADMAP.md"
type: "document"
community: "Community 165"
location: "L392"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_165
---

# #20, first part. Shapes written in Python

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[ROADMAP|docs/ROADMAP.md]] › Roadmap: every phase and step of the plan › Phase 1: STEP in, distance-field engine, see it
> **#20, first part. Shapes written in Python**
>
> - **Goes with:** #5, and P2, parts 2b and 2c.
> - **Moved here by the owner on 2026-12-10** ([[docsDECISIONS|DECISIONS.md]], U40). The step was
>   listed whole at the end of Phase 3. Its first part runs here, so that the format frozen in #5 is
>   tried by a real user while a change is still cheap. The rest stays in Phase 3.
> - **Planned / Roadmap (Modelled, not yet measured):** profiles and revolves follow when the format
>   accepts them. Blends wait for M7. Features, datums and imported solids from Python are the rest
>   of #20, in Phase 3.
> - **Implemented & Measured:** since 2026-12-10 a shape is written in Python as functions: the
>   seven basic shapes the format accepts, joined, cut, moved, turned, scaled and offset, with named
>   parameters (`python/fieldgeom/shapes.py`). The script saves a `.shape.json` that the engine
>   reads like any other. Marks 83 to 87 pass ([[reportsSTEPS_1_TO_7|reports/STEPS_1_TO_7.md]]):
>   17 files of `tests/data` rebuilt through these functions give the bytes the engine writes, one
>   script run three times gives the same bytes, the engine reads a file from Python bit for bit
>   like the hand-written one at 12,000 points, and 20 mistakes are each refused with a message
>   before a file is written. The Python package also loads parts, asks distances and runs
>   simulations ([[SIMULATE|reports/SIMULATE.md]]).
> - **How it was checked:** the same script gives the same bytes on every run. A shape written in
>   Python and the same shape written by hand give the same file. A parameter changed in the script
>   changes the shape as expected.
> - **Decided in the step (G64):** the Python layer writes the file itself and does not call the
>   engine for it. So the format is written in two places, and a test holds them to the same bytes.
>

Open in VS Code: [docs/ROADMAP.md:392](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ROADMAP.md:392)
<!-- context:end -->

## Connections
- [[Phase 1 STEP in, distance-field engine, see it]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_165