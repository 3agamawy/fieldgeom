---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "Community 168"
location: "L623"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_168
---

# Ties are broken by the lower leaf index, and inside a face set by the lower face index

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** Makes the winner, the patch id and the gradient deterministic

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 4. Imported B-rep: the face-set leaf › 4.10 Freeform faces (P5)
> - The control points give a box and a plane that bound the distance to a piece from below. A place
>   found on the surface by a few Newton steps bounds it from above.
> - Around its nearest place the squared distance minus a constant is itself a polynomial. When the
>   second differences of its control values prove it convex, the piece has one low point. If that
>   point lies in the face, the piece is done. If it lies outside, the piece's nearest place is on the
>   face's boundary, which the edges answer.
> - Where neither holds, cutting goes on until the two bounds are within 5e-5 mm. The search stops
>   after 4,000 cuts and then says how far it got: the answer's error bound is what is left.

Open in VS Code: [docs/ARCHITECTURE.md:623](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:623)
<!-- context:end -->

## Connections
- [[Deterministic, seeded, no hidden global state]] - `references` [INFERRED]
- [[From graph to program (section 5) compile gives an immutable program of leaves and a tape]] - `references` [EXTRACTED]
- [[U6 ties on coincident and tangent surfaces are broken by index and reported as bound-only]] - `semantically_similar_to` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_168