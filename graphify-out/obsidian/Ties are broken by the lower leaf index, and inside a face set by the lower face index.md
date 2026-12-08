---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "Community 16"
location: "L623"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_16
---

# Ties are broken by the lower leaf index, and inside a face set by the lower face index

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** Makes the winner, the patch id and the gradient deterministic

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 4. Imported B-rep: the face-set leaf › 4.10 Freeform faces (P5)
> **A surface that passes through itself** has no clear inside, and the rule of section 4.4 then calls
> wrong sides certain. Solids with freeform faces are therefore searched when they are prepared, from
> up to 144 places: a walk moves away from the surface without ever crossing it, so in a sound solid it
> stays on one side. When it meets both, the solid gets no side and the diagnostic
> `face_set.crossing`. Finding nothing proves nothing, and solids without freeform faces are not
> searched yet (`OPEN_QUESTIONS.md`, A7).

Open in VS Code: [docs/ARCHITECTURE.md:623](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:623)
<!-- context:end -->

## Connections
- [[Deterministic, seeded, no hidden global state]] - `references` [INFERRED]
- [[From graph to program (section 5) compile gives an immutable program of leaves and a tape]] - `references` [EXTRACTED]
- [[U6 ties on coincident and tangent surfaces are broken by index and reported as bound-only]] - `semantically_similar_to` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_16