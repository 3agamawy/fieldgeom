---
source_file: "docs/PRODUCT_ROADMAP.md"
type: "concept"
community: "Assembly Representation Mapping"
location: "L102"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Assembly_Representation_Mapping
---

# Hook P2: every result carries a PatchId; a face table with a geometric signature; a canonical text form of the graph

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsPRODUCT_ROADMAP|docs/PRODUCT_ROADMAP.md]] › Product roadmap (Phase 4) › 3. Hooks: what each earlier item must leave in place
> | Item | Hook | Used later by |
> |---|---|---|
> | P2 | Every result carries a `PatchId`. Each imported solid has a face table with a geometric signature. The graph has a canonical text form | Q1.3 face selection, Q2.3 target faces, Q4.2, Q5.1 |

Open in VS Code: [docs/PRODUCT_ROADMAP.md:102](vscode://file/C:/Users/3agamawy/fieldgeom/docs/PRODUCT_ROADMAP.md:102)
<!-- context:end -->

## Connections
- [[Face table of an imported solid STEP entity id, name, surface kind and geometric signature]] - `semantically_similar_to` [INFERRED]
- [[Hooks what each earlier item must leave in place so that Phase 4 is cheap]] - `references` [EXTRACTED]
- [[P2 B-rep to field, CPU float64 reference]] - `references` [EXTRACTED]
- [[Persistent identity (patch_id) each surface patch maps back to its face and assembly instance]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Assembly_Representation_Mapping