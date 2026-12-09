---
source_file: "docs/reports/DESIGNS.md"
type: "document"
community: "Community 355"
location: "L40"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_355
---

# What it does not do

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[DESIGNS|docs/reports/DESIGNS.md]] › Parts designed here: exact distances, on the GPU
> **What it does not do**
>
> - **The check is by samples, not a proof.** A finished table must be closed, and it is held against
>   the formula on both sides of its faces. A mistake smaller than the samples could pass.
> - **Surfaces that touch are the hard part.** Where the numbers cannot tell, the design is refused,
>   or since 2026-12-08 only the places near a face that cannot be evaluated (`SIMULATE.md`).
> - **No table for a design with an offset** (`rc_chassis`, `one_of_everything`).
> - **No table for a design that holds a STEP solid**, such as soft jaws cut from a part
>   (`OPEN_QUESTIONS.md`, B14).
> - **Edges that are no line, circle or ellipse are fitted** to within 0.000001 mm, and the processor
>   is slow near them.
> - **The table is made again after every change**, but quicker since 2026-12-08: 91 ms in place of 262
>   for `milled_part` (`SIMULATE.md`).

Open in VS Code: [docs/reports/DESIGNS.md:40](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/DESIGNS.md:40)
<!-- context:end -->

## Connections
- [[Parts designed here exact distances, on the GPU]] - `contains` [EXTRACTED]
- [[one_of_everything()]] - `references` [INFERRED]

#graphify/document #graphify/EXTRACTED #community/Community_355