---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "Community 204"
location: "L623"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_204
---

# Ties are broken by the lower leaf index, and inside a face set by the lower face index

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** Makes the winner, the patch id and the gradient deterministic

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 4. Imported B-rep: the face-set leaf › 4.10 Freeform faces (P5)
> **Trim.** Every edge of the face is followed on the surface, so it is known as a line in the
> surface's two parameters, within a stated width. A place is inside, outside or too near to such a
> line to tell. Seams and poles are crossed while following. "Too near to tell" never becomes a
> guess: the place then counts for the lower bound and not for the upper one.

Open in VS Code: [docs/ARCHITECTURE.md:623](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:623)
<!-- context:end -->

## Connections
- [[Deterministic, seeded, no hidden global state]] - `references` [INFERRED]
- [[From graph to program (section 5) compile gives an immutable program of leaves and a tape]] - `references` [EXTRACTED]
- [[U6 ties on coincident and tangent surfaces are broken by index and reported as bound-only]] - `semantically_similar_to` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_204