---
source_file: "apps/fg/view_page.html"
type: "concept"
community: "View Page and Decisions"
location: "L362"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/View_Page_and_Decisions
---

# Click an edge: the nearest piece within 7 pixels; shows its STEP entity, curve, faces and placed part

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:361-383](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:361)

```html
// ------------------------------------------------------------------------------------ picking
function nearest(px, py) {
  const w = canvas.clientWidth, h = canvas.clientHeight;
  let best = null, bestD = 7, bestZ = -Infinity;  // within 7 pixels
  for (const name of ['edges', 'chords']) {
    const layer = layers[name];
    if (!layer.visible) continue;
    const g = layer.geo;
    for (let k = 0; k < layer.count; ++k) {
      const a = toScreen([g[k * 8], g[k * 8 + 1], g[k * 8 + 2]], w, h);
      const b = toScreen([g[k * 8 + 3], g[k * 8 + 4], g[k * 8 + 5]], w, h);
      const dx = b[0] - a[0], dy = b[1] - a[1], l2 = dx * dx + dy * dy;
      const s = l2 > 0 ? Math.max(0, Math.min(1, ((px - a[0]) * dx + (py - a[1]) * dy) / l2)) : 0;
      const d = Math.hypot(px - a[0] - s * dx, py - a[1] - s * dy);
      const z = a[2] + s * (b[2] - a[2]);
      if (d < bestD - 0.75 || (d < bestD + 0.75 && d < 7 && z > bestZ)) {
        bestD = Math.min(d, bestD); bestZ = z;
        best = { name, inst: layer.ref[k * 2], edge: layer.ref[k * 2 + 1] };
      }
    }
  }
  return best;
}
```

Groups it belongs to:

- The page of fg view: offline data blocks, two edge layers, colour modes, picking and the report panel: with [[Report and model are JSON in inert script blocks; the page needs no network and no libraries]], [[Two layers of edge pieces drawn edges as polylines, and edges that cannot be drawn as a dashed red line between their ends]], [[Colour by face (an edge shows the colours of its two faces in turns), by placed part, or by curve kind]], [[Side panel from the inspect report status, model, units, bounding box, tolerance, drawing, not converted, diagnostics, parts, entity census]]
<!-- context:end -->

## Connections
- [[A link can open the page on one colouring and one picked edge]] - `conceptually_related_to` [EXTRACTED]
- [[Every item keeps the id and type of its STEP entity (SourceRef)]] - `references` [INFERRED]
- [[The browser draws and does not compute geometry picking and probing are ray casts in the engine]] - `conceptually_related_to` [INFERRED]
- [[fgview_page.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/View_Page_and_Decisions