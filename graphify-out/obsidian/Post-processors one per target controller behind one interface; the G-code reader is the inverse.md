---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "CAM, CMM and Queries"
location: "L1334"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/CAM_CMM_and_Queries
---

# Post-processors: one per target controller behind one interface; the G-code reader is the inverse

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 14. Product readiness (CAD and CAM)
> The tool axis is a direction, not a pair of machine angles, so a toolpath is independent of the
> machine. The move index is what links a point on the machined surface to the move that cut it (C3)
> and, later, to a line of G-code.
>
> **Post-processors.** One per target controller, behind one interface:

Open in VS Code: [docs/ARCHITECTURE.md:1341](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1341)
<!-- context:end -->

## Connections
- [[C3 cut playback, 3-axis and 3+2]] - `references` [EXTRACTED]
- [[First post-processor target Mazak ISO on a VARIAXIS 630-5X with an M640M]] - `references` [EXTRACTED]
- [[Product readiness (section 14) how each part of the Phase 4 product fits the core without redesign]] - `references` [EXTRACTED]
- [[Q3 output, post-processors and G-code for our own controllers]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/CAM_CMM_and_Queries