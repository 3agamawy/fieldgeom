---
source_file: "docs/PRODUCT_ROADMAP.md"
type: "concept"
community: "Exchange-File Records"
location: "L101"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Exchange-File_Records
---

# Hook P1 and P2: engine facade, job context and command log exist from the first import; the project file has a schema version

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsPRODUCT_ROADMAP|docs/PRODUCT_ROADMAP.md]] › Product roadmap (Phase 4) › 3. Hooks: what each earlier item must leave in place
> | Item | Hook | Used later by |
> |---|---|---|
> | P1, P2 | The engine facade, the job context and the command log exist from the first import, even while "import" is the only command. The project file carries a schema version | everything |

Open in VS Code: [docs/PRODUCT_ROADMAP.md:101](vscode://file/C:/Users/3agamawy/fieldgeom/docs/PRODUCT_ROADMAP.md:101)
<!-- context:end -->

## Connections
- [[Engine]] - `implements` [INFERRED]
- [[Hooks what each earlier item must leave in place so that Phase 4 is cheap]] - `references` [EXTRACTED]
- [[JobContext]] - `implements` [INFERRED]
- [[P1 STEP reader (own, read-only)]] - `references` [EXTRACTED]
- [[P2 B-rep to field, CPU float64 reference]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Exchange-File_Records