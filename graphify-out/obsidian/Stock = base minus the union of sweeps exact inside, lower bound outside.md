---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 16"
location: "L226"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_16
---

# Stock = base minus the union of sweeps: exact inside, lower bound outside

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 3. Field graph › 3.2 Distance classes
> - **An offset of a field that is only a lower bound on the relevant side produces the wrong
>   shape**, not just wrong distances. `validate` rejects it and names the fix (a `Redistance` node,
>   or restructuring). The same rule covers shells and offset-based fillets in M7. `validate` also
>   rejects a node with `complete` = false as the input of any operation that needs a true shape,
>   and names the faces responsible.

Open in VS Code: [docs/ARCHITECTURE.md:226](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:226)
<!-- context:end -->

## Connections
- [[Composition rules for distance classes union, intersection, difference, offset, sweep]] - `references` [EXTRACTED]
- [[The cusp test a 20 mm cube, a ball-end mill of R = 2 mm, 41 parallel moves 100 um apart]] - `references` [EXTRACTED]
- [[Tool sweeps behind an interface stock = base shape minus the union of swept tools]] - `references` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Community_16