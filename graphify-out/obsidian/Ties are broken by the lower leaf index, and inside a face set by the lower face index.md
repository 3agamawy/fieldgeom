---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "Community 293"
location: "L623"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_293
---

# Ties are broken by the lower leaf index, and inside a face set by the lower face index

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** Makes the winner, the patch id and the gradient deterministic

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 4. Imported B-rep: the face-set leaf › 4.10 Freeform faces (P5)
> - A ray from the point counts each passage out of the material as 1 and into it as -1. The sum says
>   how many times the surface goes around the point. At least once is inside, 0 is outside. Less than
>   0 is a pocket that is wrapped the wrong way round, and it gets no side.

Open in VS Code: [docs/ARCHITECTURE.md:624](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:624)
<!-- context:end -->

## Connections
- [[Deterministic, seeded, no hidden global state]] - `references` [INFERRED]
- [[From graph to program (section 5) compile gives an immutable program of leaves and a tape]] - `references` [EXTRACTED]
- [[U6 ties on coincident and tangent surfaces are broken by index and reported as bound-only]] - `semantically_similar_to` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_293