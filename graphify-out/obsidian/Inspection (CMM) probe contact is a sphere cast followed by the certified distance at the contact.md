---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 47"
location: "L1421"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Community_47
---

# Inspection (CMM): probe contact is a sphere cast followed by the certified distance at the contact

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 14. Product readiness (CAD and CAM)
> **Mass properties.** `query::mass_properties` uses only `range`, which every leaf must provide
> anyway for culling. Results are enclosures, so the error bound is the half-width. Closed forms for
> sphere, box and torus give the pass criteria in M7. Saye 2015, retrieved on 2026-12-04 and not read
> yet, is the candidate for faster convergence.

Open in VS Code: [docs/ARCHITECTURE.md:1421](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1421)
<!-- context:end -->

## Connections
- [[A defect traces straight to the design face, its STEP entity and instance, with its own error bound]] - `conceptually_related_to` [INFERRED]
- [[Every scan point is an independent query, the kind of work a GPU is built for]] - `conceptually_related_to` [INFERRED]
- [[Liu et al. 2020 Optimal Path Planning for Automated Dimensional Inspection]] - `conceptually_related_to` [INFERRED]
- [[Product readiness (section 14) how each part of the Phase 4 product fits the core without redesign]] - `references` [EXTRACTED]
- [[Q5 CMM inspection]] - `references` [INFERRED]
- [[Queries (section 10) closest point, ray and sphere cast, slice, deviation, clearance, engagement, mass properties]] - `references` [EXTRACTED]

#graphify/concept #graphify/INFERRED #community/Community_47