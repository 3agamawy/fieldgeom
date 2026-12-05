---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Open Questions and Later Items"
location: "L1411"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Open_Questions_and_Later_Items
---

# Deliberately left open (section 16)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture
> **16. Deliberately left open**
>
> Listed in `docs/OPEN_QUESTIONS.md`: where the GPU runs for customers, which CAD systems your files
> come from, whether B-spline edge curves should be handled before P5, the tolerance policy for
> coincident surfaces, the definition of "equal accuracy" for gate G1, the choice between NanoVDB and
> a hash grid, matching faces across re-imports, and naming of split faces.

Open in VS Code: [docs/ARCHITECTURE.md:1411](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1411)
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

#graphify/concept #graphify/EXTRACTED #community/Open_Questions_and_Later_Items