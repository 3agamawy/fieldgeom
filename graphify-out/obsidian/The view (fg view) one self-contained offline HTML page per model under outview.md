---
source_file: "docs/COST_PLAN.md"
type: "concept"
community: "Step 1 Commands and Report"
location: "L27"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Step_1_Commands_and_Report
---

# The view (fg view): one self-contained offline HTML page per model under out/view

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsCOST_PLAN|docs/COST_PLAN.md]] › Cost plan › New order
> - One self-contained HTML file per model, written under `out/view/`, which git ignores because the
>   file holds the geometry of the sample files. It works offline: plain WebGL and JavaScript inside
>   the file, no web service, no Node, no React, nothing loaded from the internet.

Open in VS Code: [docs/COST_PLAN.md:46](vscode://file/C:/Users/3agamawy/fieldgeom/docs/COST_PLAN.md:46)
<!-- context:end -->

## Connections
- [[Engine]] - `references` [INFERRED]
- [[P1.13 fg view, a 3D edge outline beside the inspect report]] - `references` [EXTRACTED]
- [[P4 upload and viewer, the first client of the engine API]] - `conceptually_related_to` [EXTRACTED]
- [[Step 1 finish P1, with the edge view (fg inspect and fg view)]] - `references` [EXTRACTED]
- [[Step 3 finish the view]] - `references` [EXTRACTED]
- [[The page of fg view is embedded in the tool as bytes at build time]] - `references` [INFERRED]
- [[fgview_page.html]] - `references` [EXTRACTED]
- [[view()]] - `implements` [INFERRED]
- [[view_page()]] - `implements` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Step_1_Commands_and_Report