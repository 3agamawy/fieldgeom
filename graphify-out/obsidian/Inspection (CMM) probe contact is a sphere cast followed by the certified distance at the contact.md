---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 5"
location: "L1421"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Community_5
---

# Inspection (CMM): probe contact is a sphere cast followed by the certified distance at the contact

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 13. The web application › 13.5 Where the GPU runs for customers (not decided)
> | Option | What the customer needs | Where their CAD files are | Cost, in outline | Main drawback |
> |---|---|---|---|---|
> | D. In the browser itself, using the browser's GPU interface (WebGPU) | a recent browser | they never leave the machine | no running cost and no installer | a second GPU backend to build and verify. That interface offers single precision only and no control of rounding, so certified bounds need wider margins. Memory limits are tighter |

Open in VS Code: [docs/ARCHITECTURE.md:1421](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1421)
<!-- context:end -->

## Connections
- [[A defect traces straight to the design face, its STEP entity and instance, with its own error bound]] - `conceptually_related_to` [INFERRED]
- [[Every scan point is an independent query, the kind of work a GPU is built for]] - `conceptually_related_to` [INFERRED]
- [[Liu et al. 2020 Optimal Path Planning for Automated Dimensional Inspection]] - `conceptually_related_to` [INFERRED]
- [[Product readiness (section 14) how each part of the Phase 4 product fits the core without redesign]] - `references` [EXTRACTED]
- [[Q5 CMM inspection]] - `references` [INFERRED]
- [[Queries (section 10) closest point, ray and sphere cast, slice, deviation, clearance, engagement, mass properties]] - `references` [EXTRACTED]

#graphify/concept #graphify/INFERRED #community/Community_5