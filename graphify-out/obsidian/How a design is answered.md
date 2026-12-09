---
source_file: "docs/reports/DESIGNS.md"
type: "document"
community: "Community 299"
location: "L31"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_299
---

# How a design is answered

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[DESIGNS|docs/reports/DESIGNS.md]] › Parts designed here: exact distances, on the GPU
> **How a design is answered**
>
> - On the processor the formula answers where it is certain of its distance, and the table answers
>   the rest. So a plain 5 mm stays 5 mm, without rounding in the last digit.
> - On the GPU the table is cut into bricks like a STEP solid.
> - Every answer names the piece of the design whose face is nearest, as before.
> - Where no table can be made, the engine says why (`scene.no_faces`) and gives the marked bounds it
>   gave before.
>

Open in VS Code: [docs/reports/DESIGNS.md:31](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/DESIGNS.md:31)
<!-- context:end -->

## Connections
- [[dot-no_faces()]] - `references` [INFERRED]
- [[Parts designed here exact distances, on the GPU]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_299