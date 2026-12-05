---
source_file: "apps/fg/view_page.html"
type: "concept"
community: "View Page and Decisions"
location: "L163"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/View_Page_and_Decisions
---

# Colour by face (an edge shows the colours of its two faces in turns), by placed part, or by curve kind

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:163-181](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:163)

```html
function colourLayer(layer, mode, isChord) {
  for (let k = 0; k < layer.count; ++k) {
    const inst = model.instances[layer.ref[k * 2]];
    const edge = model.parts[inst.part].edges[layer.ref[k * 2 + 1]];
    let a, b;
    if (isChord) {
      a = CURVE_COLOUR.unsupported; b = [20, 23, 28];  // red, broken by the background
    } else if (mode === 'instance') {
      a = b = hue(layer.ref[k * 2]);
    } else if (mode === 'curve') {
      a = b = CURVE_COLOUR[edge.curve] || CURVE_COLOUR.unsupported;
    } else {
      const f = edge.faces;
      a = f.length > 0 ? hue(faceBase[inst.part] + f[0]) : [150, 150, 150];
      b = f.length > 1 ? hue(faceBase[inst.part] + f[1]) : a;
    }
    layer.col.set([a[0], a[1], a[2], 255, b[0], b[1], b[2], 255], k * 8);
  }
}
```

Groups it belongs to:

- The page of fg view: offline data blocks, two edge layers, colour modes, picking and the report panel: with [[Report and model are JSON in inert script blocks; the page needs no network and no libraries]], [[Two layers of edge pieces drawn edges as polylines, and edges that cannot be drawn as a dashed red line between their ends]], [[Click an edge the nearest piece within 7 pixels; shows its STEP entity, curve, faces and placed part]], [[Side panel from the inspect report status, model, units, bounding box, tolerance, drawing, not converted, diagnostics, parts, entity census]]
<!-- context:end -->

## Connections
- [[Persistent identity (patch_id) each surface patch maps back to its face and assembly instance]] - `references` [INFERRED]
- [[fgview_page.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/View_Page_and_Decisions