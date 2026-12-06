---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "Exchange-File Records"
location: "L171"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Exchange-File_Records
---

# Large imported data is named by content hash (ResourceId), not stored in the graph

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** The graph stays small and readable as text, and revisions share one copy

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 3. Field graph › 3.1 Nodes, parameters and ids
> Large imported data is not stored inside the graph. A `FaceSet` node names its data by content
> hash, and the project keeps the blob (section 12.4). The graph stays small and readable as text, and
> two revisions that use the same solid share one copy.

Open in VS Code: [docs/ARCHITECTURE.md:171](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:171)
<!-- context:end -->

## Connections
- [[A project is saved as canonical JSON plus resources named by content hash]] - `references` [INFERRED]
- [[Field graph (section 3) nodes, parameters and ids]] - `references` [EXTRACTED]
- [[H7 an imported solid is named in a shape file by its content id, and its data is not stored yet]] - `references` [INFERRED]
- [[S9 imported data is stored beside the project by content hash, not inside the graph]] - `semantically_similar_to` [INFERRED]
- [[Serialization one canonical JSON document that always produces the same bytes]] - `references` [EXTRACTED]

#graphify/rationale #graphify/INFERRED #community/Exchange-File_Records