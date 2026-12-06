---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Product Readiness and Identity"
location: "L1289"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# Serialization: one canonical JSON document that always produces the same bytes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 14. Product readiness (CAD and CAM)
> **Undo and redo.** Section 12.3. A consequence of immutable revisions, not a separate mechanism.
>
> **Serialization.** One canonical JSON document: a schema version, the parameter table, and the
> nodes sorted by id, each with its kind, inputs, arguments, resources and name. Numbers are written
> in the shortest form that reads back to the same float64. The same project always produces the
> same bytes, so files can be compared as text and `diff` can report added, removed and changed nodes
> by id. Imported data is referenced by hash and stored beside it.

Open in VS Code: [docs/ARCHITECTURE.md:1349](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1349)
<!-- context:end -->

## Connections
- [[Large imported data is named by content hash (ResourceId), not stored in the graph]] - `references` [EXTRACTED]
- [[Product readiness (section 14) how each part of the Phase 4 product fits the core without redesign]] - `references` [EXTRACTED]
- [[The field graph is the design model parametric, editable, serializable, diffable]] - `references` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Product_Readiness_and_Identity