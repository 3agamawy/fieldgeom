---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Reference Rules and Papers"
location: "L1301"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Reference_Rules_and_Papers
---

# Mass properties as enclosures computed from ranges

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 14. Product readiness (CAD and CAM)
> **Mass properties.** `query::mass_properties` uses only `range`, which every leaf must provide
> anyway for culling. Results are enclosures, so the error bound is the half-width. Closed forms for
> sphere, box and torus give the pass criteria in M7. Saye 2015, retrieved on 2026-12-04 and not read
> yet, is the candidate for faster convergence.

Open in VS Code: [docs/ARCHITECTURE.md:1301](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1301)
<!-- context:end -->

## Connections
- [[M7 CAD modeling layer]] - `references` [EXTRACTED]
- [[Product readiness (section 14) how each part of the Phase 4 product fits the core without redesign]] - `references` [EXTRACTED]
- [[Ranges (section 6.3) the leaf's own range intersected with the centre value plus or minus the rate bound]] - `references` [EXTRACTED]
- [[Saye 2015 High-Order Quadrature for Implicitly Defined Surfaces and Volumes]] - `cites` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Reference_Rules_and_Papers