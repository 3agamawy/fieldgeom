---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 328"
location: "L1337"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_328
---

# Serialization: one canonical JSON document that always produces the same bytes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 12. Engine API, jobs, commands and the project model › 12.6 Service interface
> Meshes travel as binary glTF with one extra per-vertex attribute holding the patch id, so the
> browser can colour and highlight by face without asking again. Slices travel as raw arrays with a
> small JSON header.

Open in VS Code: [docs/ARCHITECTURE.md:1337](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1337)
<!-- context:end -->

## Connections
- [[As built in step 2b the canonical JSON document is the shape file; diff and the store for imported data are not built yet]] - `references` [EXTRACTED]
- [[H1 a shape file is the graph's own JSON in one fixed form; the same shape always gives the same bytes]] - `references` [EXTRACTED]
- [[Large imported data is named by content hash (ResourceId), not stored in the graph]] - `references` [EXTRACTED]
- [[Part 2b, fields without STEP a shape file that fg probe and fg view accept; it is the graph's own canonical JSON]] - `references` [EXTRACTED]
- [[Product readiness (section 14) how each part of the Phase 4 product fits the core without redesign]] - `references` [EXTRACTED]
- [[The field graph is the design model parametric, editable, serializable, diffable]] - `references` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Community_328