---
source_file: "docs/ROADMAP.md"
type: "document"
community: "Community 165"
location: "L337"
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
> - **Planned / Roadmap (Modelled, not yet measured):** a shape is written in Python as functions:
>   the basic shapes the format already accepts, joined, cut and moved, with named parameters. The
>   script saves a `.shape.json` that the engine reads like any other. Profiles and revolves follow
>   when #5 accepts them. Blends wait for M7.
> - **Implemented & Measured:** the Python package loads parts, asks distances and runs simulations
>   ([[SIMULATE|reports/SIMULATE.md]]). It does not write shapes. A shape file is written
>   by hand or by a tool.
> - **How it would be checked (proposal):** the same script gives the same bytes on every run. A
>   shape written in Python and the same shape written by hand give the same file and the same
>   fingerprint. A parameter changed in the script changes the shape as expected.
> - **Open:** whether the Python layer writes the file itself or calls the engine to write it, which
>   decides where the format lives. Settled in the step's spec.
>

Open in VS Code: [docs/ROADMAP.md:337](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ROADMAP.md:337)
<!-- context:end -->

## Connections
- [[Phase 1 STEP in, distance-field engine, see it]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_165