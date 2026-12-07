---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 188"
location: "L1404"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_188
---

# As built in step 2b: the canonical JSON document is the shape file; diff and the store for imported data are not built yet

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 14. Product readiness (CAD and CAM)
> **Serialization.** One canonical JSON document: a schema version, the parameter table, and the
> nodes sorted by id, each with its kind, inputs, arguments, resources and name. Numbers are written
> in the shortest form that reads back to the same float64. The same project always produces the
> same bytes, so files can be compared as text and `diff` can report added, removed and changed nodes
> by id. Imported data is referenced by hash and stored beside it.

Open in VS Code: [docs/ARCHITECTURE.md:1404](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1404)
<!-- context:end -->

## Connections
- [[H1 a shape file is the graph's own JSON in one fixed form; the same shape always gives the same bytes]] - `references` [EXTRACTED]
- [[Serialization one canonical JSON document that always produces the same bytes]] - `references` [EXTRACTED]
- [[Shape]] - `implements` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Community_188