---
source_file: "apps/fg/view_page.html"
type: "rationale"
community: "View Page and Decisions"
location: "L76"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/View_Page_and_Decisions
---

# Report and model are JSON in inert script blocks; the page needs no network and no libraries

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** The page must open from the file alone, on any machine

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:76-88](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:76)

```html
<script id="fg-report" type="application/json">/*FG_REPORT*/</script>
<script id="fg-model" type="application/json">/*FG_MODEL*/</script>
<script>
'use strict';
// Everything below runs from this file alone: no network, no libraries.
const $ = (id) => document.getElementById(id);
function fail(message) {
  const box = $('fail');
  box.style.display = 'block';
  box.textContent = 'This page could not draw the model.\n' + message;
  document.body.dataset.fgStatus = 'error';
}
window.addEventListener('error', (e) => fail(e.message));
```

Groups it belongs to:

- The page of fg view: offline data blocks, two edge layers, colour modes, picking and the report panel: with [[Two layers of edge pieces drawn edges as polylines, and edges that cannot be drawn as a dashed red line between their ends]], [[Colour by face (an edge shows the colours of its two faces in turns), by placed part, or by curve kind]], [[Click an edge the nearest piece within 7 pixels; shows its STEP entity, curve, faces and placed part]], [[Side panel from the inspect report status, model, units, bounding box, tolerance, drawing, not converted, diagnostics, parts, entity census]]
<!-- context:end -->

## Connections
- [[R8 fg view holds its data as JSON in inert script blocks and builds all text with textContent]] - `semantically_similar_to` [INFERRED]
- [[fgview_page.html]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/View_Page_and_Decisions