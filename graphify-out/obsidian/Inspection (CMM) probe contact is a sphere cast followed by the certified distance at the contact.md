---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 144"
location: "L1421"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Community_144
---

# Inspection (CMM): probe contact is a sphere cast followed by the certified distance at the contact

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 14. Product readiness (CAD and CAM)
> *As built in step 2b* (`graph/shape.h`, `DECISIONS.md` H1 to H10): the document is the shape file,
> `"fieldgeom_shape": 1`, with the root node and the units beside the tables. `graph::to_json` writes
> it and `graph::from_json` reads it strictly. `Engine::load` accepts it beside STEP and tells it by
> its content, so `fg probe` and `fg view` take either. Not built yet: `diff`, and the store for
> imported data (a file that names an imported solid loads without a field and says so).

Open in VS Code: [docs/ARCHITECTURE.md:1421](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1421)
<!-- context:end -->

## Connections
- [[A defect traces straight to the design face, its STEP entity and instance, with its own error bound]] - `conceptually_related_to` [INFERRED]
- [[Every scan point is an independent query, the kind of work a GPU is built for]] - `conceptually_related_to` [INFERRED]
- [[Liu et al. 2020 Optimal Path Planning for Automated Dimensional Inspection]] - `conceptually_related_to` [INFERRED]
- [[Product readiness (section 14) how each part of the Phase 4 product fits the core without redesign]] - `references` [EXTRACTED]
- [[Q5 CMM inspection]] - `references` [INFERRED]
- [[Queries (section 10) closest point, ray and sphere cast, slice, deviation, clearance, engagement, mass properties]] - `references` [EXTRACTED]

#graphify/concept #graphify/INFERRED #community/Community_144