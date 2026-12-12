---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 2"
location: "L226"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_2
---

# Stock = base minus the union of sweeps: exact inside, lower bound outside

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 3. Field graph › 3.2 Distance classes
> | Node | Outside | Inside | Why |
> |---|---|---|---|
> | Union (min) of A, B, including an assembly of instances | weaker(A.out, B.out) | L at best | distance to a union is the smaller distance; inside, min only gives the deeper penetration |

Open in VS Code: [docs/ARCHITECTURE.md:226](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:226)
<!-- context:end -->

## Connections
- [[Composition rules for distance classes union, intersection, difference, offset, sweep]] - `references` [EXTRACTED]
- [[The cusp test a 20 mm cube, a ball-end mill of R = 2 mm, 41 parallel moves 100 um apart]] - `references` [EXTRACTED]
- [[Tool sweeps behind an interface stock = base shape minus the union of swept tools]] - `references` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Community_2