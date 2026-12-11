---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "Community 3"
location: "L171"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_3
---

# Large imported data is named by content hash (ResourceId), not stored in the graph

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** The graph stays small and readable as text, and revisions share one copy

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 3. Field graph › 3.1 Nodes, parameters and ids
> The graph is a directed acyclic graph, so a sub-shape can be used more than once. An assembly is a
> union of `Transform` nodes over shared `FaceSet` nodes. All state is in the `Graph` value. There is
> no global registry.

Open in VS Code: [docs/ARCHITECTURE.md:172](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:172)
<!-- context:end -->

## Connections
- [[A project is saved as canonical JSON plus resources named by content hash]] - `references` [INFERRED]
- [[Field graph (section 3) nodes, parameters and ids]] - `references` [EXTRACTED]
- [[H7 an imported solid is named in a shape file by its content id, and its data is not stored yet]] - `references` [INFERRED]
- [[S9 imported data is stored beside the project by content hash, not inside the graph]] - `semantically_similar_to` [INFERRED]
- [[Serialization one canonical JSON document that always produces the same bytes]] - `references` [EXTRACTED]

#graphify/rationale #graphify/INFERRED #community/Community_3