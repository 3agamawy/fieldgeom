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
> **Parametric editing.** Numeric arguments are literals or named parameters. An edit is a command
> that produces a new `Graph` value. Recompiling and comparing leaves by id gives the region to
> rebuild (section 5), so re-evaluation after a parameter change costs in proportion to what changed.
> Feature history is an ordered view over the same nodes: `suppressed` and stable ids are already
> there (the brief decides both views, API first, history in M7).

Open in VS Code: [docs/ARCHITECTURE.md:1289](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1289)
<!-- context:end -->

## Connections
- [[Large imported data is named by content hash (ResourceId), not stored in the graph]] - `references` [EXTRACTED]
- [[Product readiness (section 14) how each part of the Phase 4 product fits the core without redesign]] - `references` [EXTRACTED]
- [[The field graph is the design model parametric, editable, serializable, diffable]] - `references` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Product_Readiness_and_Identity