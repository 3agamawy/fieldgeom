---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "View Page Builder"
location: "L881"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/View_Page_Builder
---

# Not given yet: a stable face name across re-imports, and names for the pieces of a split face

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 9. Identity and provenance
> - A stable name for a face **across re-imports**. When a customer edits the part in their CAD
>   system and exports again, entity ids change. Matching old faces to new ones needs the names some
>   systems write into the file, or the geometric signature. The table holds both. The matching
>   itself is not planned before P6 shows what your files contain.

Open in VS Code: [docs/ARCHITECTURE.md:922](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:922)
<!-- context:end -->

## Connections
- [[C5 matching faces between two exports of the same part]] - `conceptually_related_to` [INFERRED]
- [[Farjana, Han 2018 Persistent Identification of Topological Entities in CAD (not retrieved)]] - `cites` [EXTRACTED]
- [[Identity and provenance (section 9) PatchId is (node, face, instance), from ids that are never reused]] - `references` [EXTRACTED]
- [[M7 CAD modeling layer]] - `references` [EXTRACTED]
- [[P6 hardening on real files]] - `references` [EXTRACTED]
- [[U12 naming of faces that an edit splits or merges is done in M7]] - `semantically_similar_to` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/View_Page_Builder