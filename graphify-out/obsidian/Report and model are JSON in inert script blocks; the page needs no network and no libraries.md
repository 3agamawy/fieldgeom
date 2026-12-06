---
source_file: "apps/fg/view_page.html"
type: "rationale"
community: "Community 124"
location: "L76"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_124
---

# Report and model are JSON in inert script blocks; the page needs no network and no libraries

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** The page must open from the file alone, on any machine

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:76-100](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:76)

```html
        <label><input type="radio" name="slice-axis" value="z"> z</label>
        <input type="range" id="slice-at" min="0" max="0" step="1" value="0">
        <span id="slice-pos" class="mono"></span>
        <select id="slice-layer">
          <option value="distance">distance</option>
          <option value="face">nearest face</option>
          <option value="bound">error bound</option>
          <option value="status">status</option>
        </select>
      </div>
      <div><button id="fit">Fit</button>
        <span class="dim">drag: rotate &middot; right drag or shift+drag: move &middot; wheel: zoom &middot; click an edge</span>
      </div>
    </div>
    <div id="fail"></div>
    <div id="pick" class="dim">Nothing selected. Click an edge.</div>
    <div id="legend"><div id="edge-legend"></div><div id="slice-legend"></div><div id="slice-probe"></div></div>
  </main>
</div>
<script id="fg-report" type="application/json">/*FG_REPORT*/</script>
<script id="fg-model" type="application/json">/*FG_MODEL*/</script>
<script id="fg-slices" type="application/json">/*FG_SLICES*/</script>
<script>
'use strict';
// Everything below runs from this file alone: no network, no libraries.
```

Groups it belongs to:

- The page of fg view: offline data blocks, two edge layers, colour modes, picking and the report panel: with [[Two layers of edge pieces drawn edges as polylines, and edges that cannot be drawn as a dashed red line between their ends]], [[Colour by face (an edge shows the colours of its two faces in turns), by placed part, or by curve kind]], [[Click an edge the nearest piece within 7 pixels; shows its STEP entity, curve, faces and placed part]], [[Side panel from the inspect report status, model, units, bounding box, tolerance, drawing, not converted, diagnostics, parts, entity census]]
<!-- context:end -->

## Connections
- [[R8 fg view holds its data as JSON in inert script blocks and builds all text with textContent]] - `semantically_similar_to` [INFERRED]
- [[fgview_page.html]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_124