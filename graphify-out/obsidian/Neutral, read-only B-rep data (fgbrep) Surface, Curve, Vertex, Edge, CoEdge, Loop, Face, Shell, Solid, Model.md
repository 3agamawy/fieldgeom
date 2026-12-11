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
> The table is covered by the P2 property tests: declared-EXACT sides are compared with brute-force
> distances, declared-LOWER-BOUND sides are attacked with counterexample searches, and a known crease
> case checks that the classifier does not claim EXACT where it is not. Hart 1996 and Barbier 2025,
> read in the second pass, agree with the rules for union, intersection, complement and difference.
> The per-side tracking is my own derivation.

Open in VS Code: [docs/ARCHITECTURE.md:245](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:245)
<!-- context:end -->

## Connections
- [[Every item keeps the id and type of its STEP entity (SourceRef)]] - `references` [EXTRACTED]
- [[Model]] - `implements` [EXTRACTED]
- [[P1 goal read a STEP file into neutral B-rep data, check it, and say exactly what is in it]] - `references` [EXTRACTED]
- [[The face-set leaf (section 4) an imported solid is one leaf with the exact distance to its trimmed faces]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_33