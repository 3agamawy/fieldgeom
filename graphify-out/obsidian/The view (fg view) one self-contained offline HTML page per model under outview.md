---
source_file: "docs/COST_PLAN.md"
type: "concept"
community: "Cost Plan and README"
location: "L27"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Cost_Plan_and_README
---

# The view (fg view): one self-contained offline HTML page per model under out/view

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsCOST_PLAN|docs/COST_PLAN.md]] › Cost plan › New order
> **The view (`fg view`):**
> - One self-contained HTML file per model, written under `out/view/`, which git ignores because the
>   file holds the geometry of the sample files. It works offline: plain WebGL and JavaScript inside
>   the file, no web service, no Node, no React, nothing loaded from the internet.
> - Step 1: a 3D outline of every edge that can be rotated, zoomed and panned, coloured by face or by
>   assembly instance. Clicking an edge shows its edge id, face ids, instance and STEP entity number.
>   Beside it, the `fg inspect` report: units and the conversion applied, bounding box in mm, entity
>   census, unsupported list, warnings, measured tolerance.
> - Edges are drawn from the reader's curves, B-spline edges included, at a stated chord tolerance.
>   An edge that cannot be drawn is listed in the page, never left out silently.
> - `fg view` reads the model through the engine facade like any other client. The page is laid out
>   so that step 2 adds slice layers to it rather than replacing it.
> - It is not the P4 viewer. Expect part of it to be redone when P4 is built.

Open in VS Code: [docs/COST_PLAN.md:27](vscode://file/C:/Users/3agamawy/fieldgeom/docs/COST_PLAN.md:27)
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

#graphify/concept #graphify/EXTRACTED #community/Cost_Plan_and_README