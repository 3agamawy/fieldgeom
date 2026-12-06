---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "CAM, CMM and Queries"
location: "L1373"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/CAM_CMM_and_Queries
---

# Inspection (CMM): probe contact is a sphere cast followed by the certified distance at the contact

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 14. Product readiness (CAD and CAM)
> **Sketch profiles, blends, shell, patterns.** A 2D profile is a field in two dimensions built from
> the same node kinds. Extruding or revolving an exact 2D distance gives an exact 3D distance. Each
> blend, shell and pattern is a node kind whose distance class is known in advance (section 3.2).
> Where a feature needs a true distance from a composite that only has a bound, the `Redistance` node
> supplies it.

Open in VS Code: [docs/ARCHITECTURE.md:1374](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1374)
<!-- context:end -->

## Connections
- [[A defect traces straight to the design face, its STEP entity and instance, with its own error bound]] - `conceptually_related_to` [INFERRED]
- [[Every scan point is an independent query, the kind of work a GPU is built for]] - `conceptually_related_to` [INFERRED]
- [[Liu et al. 2020 Optimal Path Planning for Automated Dimensional Inspection]] - `conceptually_related_to` [INFERRED]
- [[Product readiness (section 14) how each part of the Phase 4 product fits the core without redesign]] - `references` [EXTRACTED]
- [[Q5 CMM inspection]] - `references` [INFERRED]
- [[Queries (section 10) closest point, ray and sphere cast, slice, deviation, clearance, engagement, mass properties]] - `references` [EXTRACTED]

#graphify/concept #graphify/INFERRED #community/CAM_CMM_and_Queries