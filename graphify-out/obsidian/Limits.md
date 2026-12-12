---
source_file: "docs/reports/STEP4.md"
type: "document"
community: "Community 280"
location: "L49"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_280
---

# Limits

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[reportsSTEP4|docs/reports/STEP4.md]] › Step 4: the GPU speed check
> **Limits**
>
> - 34 faces of `nist_ctc_02_asme1_rc` are not evaluated yet (P5), and 9% of its points are unknown.
> - Memory and build time are high on two parts, and the bricks are built on the processor.
> - The processor code is not hand-vectorised. If it were, the card's lead would shrink.
> - The constants of the error bound were derived by hand and are checked by tests, not proven by a
>   tool.
> - Near the axis of a cylinder, cone or torus points still go back. On small parts that share can
>   be large: 24.5% on the fixture `wedge`.
> - One card, of 2016. Nothing here says what a newer one does.
>
> How it is built: `DECISIONS.md`, G1 to G9.

Open in VS Code: [docs/reports/STEP4.md:49](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/STEP4.md:49)
<!-- context:end -->

## Connections
- [[Step 4 the GPU speed check_1]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_280