---
source_file: "docs/reports/STEP4.md"
type: "document"
community: "Community 280"
location: "L38"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_280
---

# What it tells us

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[reportsSTEP4|docs/reports/STEP4.md]] › Step 4: the GPU speed check
> **What it tells us**
>
> - **Most of the gain is the bricks, not the card.** On the same processor they answer 87 to 470
>   times as many points a second as the reference, at a wider but stated error.
> - **The card itself is fast, and moving the data is not.** Alone it is 3.6x to 4.0x the processor
>   on scattered points and 14x to 66x on slices. On slices the transfers take most of the time:
>   24 bytes go up for each point and 28 come back.
> - **A few hard points cost a lot.** On `nist_ctc_02_asme1_rc` 0.3% of the points go back, and they
>   take more than half of the time. Nearly all of them lie beside spline and ellipse edges, which
>   give a distance in the bricks but do not tell the side.
>

Open in VS Code: [docs/reports/STEP4.md:38](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/STEP4.md:38)
<!-- context:end -->

## Connections
- [[Step 4 the GPU speed check_1]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_280