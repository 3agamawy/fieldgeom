---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "Reference Rules and Papers"
location: "L220"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Reference_Rules_and_Papers
---

# An offset of a field that is only a lower bound gives the wrong shape, so validate rejects it

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 3. Field graph › 3.2 Distance classes
> - **An offset of a field that is only a lower bound on the relevant side produces the wrong
>   shape**, not just wrong distances. `validate` rejects it and names the fix (a `Redistance` node,
>   or restructuring). The same rule covers shells and offset-based fillets in M7. `validate` also
>   rejects a node with `complete` = false as the input of any operation that needs a true shape,
>   and names the faces responsible.

Open in VS Code: [docs/ARCHITECTURE.md:220](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:220)
<!-- context:end -->

## Connections
- [[Bálint, Valasek, Gergó 2019 Operations on Signed Distance Functions]] - `conceptually_related_to` [INFERRED]
- [[Composition rules for distance classes union, intersection, difference, offset, sweep]] - `references` [EXTRACTED]
- [[M7 CAD modeling layer]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Reference_Rules_and_Papers