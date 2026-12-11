---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "Community 9"
location: "L623"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_9
---

# Ties are broken by the lower leaf index, and inside a face set by the lower face index

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** Makes the winner, the patch id and the gradient deterministic

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 4. Imported B-rep: the face-set leaf › 4.10 Freeform faces (P5)
> **One kind of surface.** Every freeform surface is turned into a grid of Bezier patches, with
> weights where it has them. A B-spline surface is cut at its knots. A surface of linear extrusion is
> its profile times a line. A surface of revolution is four quarter arcs times its profile. All three
> are the same surface as the file's, up to rounding. An endless surface is cut at the box of the
> face's boundary. A profile that meets its axis is cut there.

Open in VS Code: [docs/ARCHITECTURE.md:623](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:623)
<!-- context:end -->

## Connections
- [[Deterministic, seeded, no hidden global state]] - `references` [INFERRED]
- [[From graph to program (section 5) compile gives an immutable program of leaves and a tape]] - `references` [EXTRACTED]
- [[U6 ties on coincident and tangent surfaces are broken by index and reported as bound-only]] - `semantically_similar_to` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_9