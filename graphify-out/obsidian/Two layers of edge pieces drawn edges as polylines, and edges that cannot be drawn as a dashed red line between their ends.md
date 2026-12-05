---
source_file: "apps/fg/view_page.html"
type: "concept"
community: "View Page and Decisions"
location: "L129"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/View_Page_and_Decisions
---

# Two layers of edge pieces: drawn edges as polylines, and edges that cannot be drawn as a dashed red line between their ends

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:129-160](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:129)

```html
function buildLayer(wantDrawn) {
  let count = 0;
  for (const inst of model.instances) {
    for (const edge of model.parts[inst.part].edges) {
      if (edge.drawn === wantDrawn) count += Math.max(0, edge.points.length / 3 - 1);
    }
  }
  const layer = { count, geo: new Float32Array(count * 8), col: new Uint8Array(count * 8),
                  ref: new Uint32Array(count * 2), visible: true };
  let k = 0;
  model.instances.forEach((inst, ii) => {
    const part = model.parts[inst.part];
    part.edges.forEach((edge, ei) => {
      if (edge.drawn !== wantDrawn) return;
      const p = edge.points;
      let prev = place(inst.matrix, p[0], p[1], p[2]);
      let along = 0;
      for (let i = 3; i + 2 < p.length; i += 3) {
        const next = place(inst.matrix, p[i], p[i + 1], p[i + 2]);
        const len = Math.hypot(next[0] - prev[0], next[1] - prev[1], next[2] - prev[2]);
        layer.geo.set([prev[0], prev[1], prev[2], next[0], next[1], next[2], along, along + len],
                      k * 8);
        layer.ref[k * 2] = ii;
        layer.ref[k * 2 + 1] = ei;
        along += len;
        prev = next;
        ++k;
      }
    });
  });
  return layer;
}
```

Groups it belongs to:

- The page of fg view: offline data blocks, two edge layers, colour modes, picking and the report panel: with [[Report and model are JSON in inert script blocks; the page needs no network and no libraries]], [[Colour by face (an edge shows the colours of its two faces in turns), by placed part, or by curve kind]], [[Click an edge the nearest piece within 7 pixels; shows its STEP entity, curve, faces and placed part]], [[Side panel from the inspect report status, model, units, bounding box, tolerance, drawing, not converted, diagnostics, parts, entity census]]
<!-- context:end -->

## Connections
- [[Never fail silently unsupported or malformed STEP entities are reported in the API and UI]] - `references` [INFERRED]
- [[R4 B-spline curves of edges are read as data, for drawing and measuring only]] - `references` [INFERRED]
- [[fgview_page.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/INFERRED #community/View_Page_and_Decisions