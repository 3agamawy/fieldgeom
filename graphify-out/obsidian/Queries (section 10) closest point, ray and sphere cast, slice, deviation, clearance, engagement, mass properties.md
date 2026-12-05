---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "CAM, CMM and Queries"
location: "L891"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/CAM_CMM_and_Queries
---

# Queries (section 10): closest point, ray and sphere cast, slice, deviation, clearance, engagement, mass properties

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 9. Identity and provenance
> **Features, from step 2** (`specs/P2.md`, section 9; `DECISIONS.md`, U19). The feature layer is the
> `Feature` record of `PRODUCT_ROADMAP.md`, section 4, built early, with datums beside it. A feature
> names its faces by role, and a reference is stored as data (feature, role, origin, number) that
> resolves to a `PatchId`, so it survives a feature being rebuilt from other nodes. A name that is
> lost is reported and never replaced by the nearest face. The layer is records over the graph: it
> adds no evaluation code. "Feature" means a design feature everywhere; the part of a patch that a
> point lies on (face interior, edge or vertex) is an `ElementRef`.

Open in VS Code: [docs/ARCHITECTURE.md:891](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:891)
<!-- context:end -->

## Connections
- [[Bank, Bugdayci 2026 FusionCut, B-rep cutter-workpiece engagement]] - `cites` [EXTRACTED]
- [[C3 cut playback, 3-axis and 3+2]] - `references` [EXTRACTED]
- [[Hart 1996 Sphere Tracing]] - `cites` [EXTRACTED]
- [[Inspection (CMM) probe contact is a sphere cast followed by the certified distance at the contact]] - `references` [EXTRACTED]
- [[M7 CAD modeling layer]] - `references` [EXTRACTED]
- [[Machine models a chain of axes with solids that are fields; collision is queryclearance]] - `references` [EXTRACTED]
- [[Module query (fgquery) probe, closest point, casts, slices, clearance, deviation, mass properties]] - `references` [INFERRED]
- [[P2 B-rep to field, CPU float64 reference]] - `references` [EXTRACTED]
- [[P4 upload and viewer, the first client of the engine API]] - `references` [EXTRACTED]
- [[Q5 CMM inspection]] - `references` [EXTRACTED]
- [[Queries closest point, ray and sphere cast, engagement volume, collision, clearance]] - `references` [INFERRED]
- [[The browser draws and does not compute geometry picking and probing are ray casts in the engine]] - `references` [EXTRACTED]
- [[The witness check a bound becomes a certified distance when the siblings are tested at the closest point]] - `references` [EXTRACTED]
- [[docsARCHITECTURE]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/CAM_CMM_and_Queries