---
source_file: "docs/PRODUCT_ROADMAP.md"
type: "concept"
community: "Community 168"
location: "L101"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_168
---

# Hook P1 and P2: engine facade, job context and command log exist from the first import; the project file has a schema version

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsPRODUCT_ROADMAP|docs/PRODUCT_ROADMAP.md]] › Product roadmap (Phase 4) › 3. Hooks: what each earlier item must leave in place
> | Item | Hook | Used later by |
> |---|---|---|
> | P1 | The importer interface returns diagnostics, an entity census, units, the assembly tree and the source entity of every face. Face names in the file are kept | Q1.4, Q1.5, Q4.4, every later importer |

Open in VS Code: [docs/PRODUCT_ROADMAP.md:121](vscode://file/C:/Users/3agamawy/fieldgeom/docs/PRODUCT_ROADMAP.md:121)
<!-- context:end -->

## Connections
- [[Engine_1]] - `implements` [INFERRED]
- [[Hooks what each earlier item must leave in place so that Phase 4 is cheap]] - `references` [EXTRACTED]
- [[JobContext]] - `implements` [INFERRED]
- [[P1 STEP reader (own, read-only)]] - `references` [EXTRACTED]
- [[P2 B-rep to field, CPU float64 reference]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_168