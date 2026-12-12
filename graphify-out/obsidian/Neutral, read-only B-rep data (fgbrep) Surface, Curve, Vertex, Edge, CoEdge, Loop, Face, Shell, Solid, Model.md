---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 33"
location: "L245"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_33
---

# Neutral, read-only B-rep data (fg::brep): Surface, Curve, Vertex, Edge, CoEdge, Loop, Face, Shell, Solid, Model

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 3. Field graph › 3.2 Distance classes
> - **An imported solid is EXACT on both sides**, like a primitive and unlike a Boolean expression of
>   primitives. That is the reason for importing it as one leaf (section 4).
> - **An offset of a field that is only a lower bound on the relevant side produces the wrong
>   shape**, not just wrong distances. `validate` rejects it and names the fix (a `Redistance` node,
>   or restructuring). The same rule covers shells and offset-based fillets in M7. `validate` also
>   rejects a node with `complete` = false as the input of any operation that needs a true shape,
>   and names the faces responsible.
> - **Stock = base - union of sweeps (Phase 2) has an EXACT inside and a LOWER BOUND outside.** "How
>   much material is left at this point" is exact with no extra work. "How far is this point in the
>   air from the material" is a bound near cusps and is exact wherever the witness check succeeds.

Open in VS Code: [docs/ARCHITECTURE.md:245](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:245)
<!-- context:end -->

## Connections
- [[Every item keeps the id and type of its STEP entity (SourceRef)]] - `references` [EXTRACTED]
- [[Model]] - `implements` [EXTRACTED]
- [[P1 goal read a STEP file into neutral B-rep data, check it, and say exactly what is in it]] - `references` [EXTRACTED]
- [[The face-set leaf (section 4) an imported solid is one leaf with the exact distance to its trimmed faces]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_33