---
source_file: "apps/fg/view_page.html"
type: "concept"
community: "Community 144"
location: "L129"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Community_144
---

# Two layers of edge pieces: drawn edges as polylines, and edges that cannot be drawn as a dashed red line between their ends

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:129-147](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:129)

```html
    </div>
    <div id="fail"></div>
    <div id="bottom"><div id="pick" class="dim"></div><div id="readout"></div></div>
  </main>
</div>
<script id="fg-report" type="application/json">/*FG_REPORT*/</script>
<script id="fg-model" type="application/json">/*FG_MODEL*/</script>
<script id="fg-slices" type="application/json">/*FG_SLICES*/</script>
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

- The page of fg view: offline data blocks, two edge layers, colour modes, picking and the report panel: with [[Report and model are JSON in inert script blocks; the page needs no network and no libraries]], [[Colour by face (an edge shows the colours of its two faces in turns), by placed part, or by curve kind]], [[Click an edge the nearest piece within 7 pixels; shows its STEP entity, curve, faces and placed part]], [[Side panel from the inspect report status, model, units, bounding box, tolerance, drawing, not converted, diagnostics, parts, entity census]]
<!-- context:end -->

## Connections
- [[Never fail silently unsupported or malformed STEP entities are reported in the API and UI]] - `references` [INFERRED]
- [[R4 B-spline curves of edges are read as data, for drawing and measuring only]] - `references` [INFERRED]
- [[fgview_page.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/INFERRED #community/Community_144