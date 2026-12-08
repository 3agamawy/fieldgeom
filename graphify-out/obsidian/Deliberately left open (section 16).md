---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 133"
location: "L1459"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_133
---

# Deliberately left open (section 16)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 14. Product readiness (CAD and CAM)
> **Persistent identity and picking.** Every evaluation result carries a `PatchId` (section 9). Mesh
> triangles, slices, mass-property contributions, deviation reports, probe points and toolpath
> targets inherit it. Picking is a ray cast that returns it. Design-side names are node names plus
> face numbers. Manufacturing provenance is the sweep node plus the move index. Both are the same
> mechanism.

Open in VS Code: [docs/ARCHITECTURE.md:1460](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1460)
<!-- context:end -->

## Connections
- [[A2 which CAD systems and STEP exporters do the customers use]] - `references` [EXTRACTED]
- [[A3 should B-spline edge curves be handled before P5 Recommendation yes]] - `references` [EXTRACTED]
- [[C1 where does the GPU run for customers Four options workstation, hosted, on-site server, WebGPU]] - `references` [EXTRACTED]
- [[C3 the NanoVDB licence is Apache 2.0; nothing is built on it]] - `references` [EXTRACTED]
- [[C5 matching faces between two exports of the same part]] - `references` [EXTRACTED]
- [[U11 the three thesis-check definitions are settled before gate G1]] - `references` [INFERRED]
- [[U12 naming of faces that an edit splits or merges is done in M7]] - `references` [INFERRED]
- [[U6 ties on coincident and tangent surfaces are broken by index and reported as bound-only]] - `references` [INFERRED]
- [[docsARCHITECTURE]] - `references` [EXTRACTED]
- [[docsOPEN_QUESTIONS]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_133