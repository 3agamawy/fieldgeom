---
source_file: "apps/fg/view_page.html"
type: "concept"
community: "Community 124"
location: "L129"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Community_124
---

# Two layers of edge pieces: drawn edges as polylines, and edges that cannot be drawn as a dashed red line between their ends

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:128-143](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:128)

```html
// ----------------------------------------------------------------------------------- geometry
// One entry per straight piece of an edge, of every place where a part stands.
const CURVE_COLOUR = { line: [142, 190, 255], circle: [99, 210, 151], ellipse: [242, 193, 78],
                       b_spline: [226, 122, 255], unsupported: [255, 107, 107] };
function hue(n) {  // a colour per number, far from its neighbours
  const h = (n * 0.61803398875) % 1, s = 0.62, l = 0.62;
  const f = (k) => {
    const t = (k + h * 12) % 12;
    return Math.round(255 * (l - s * Math.min(l, 1 - l) * Math.max(-1, Math.min(t - 3, 9 - t, 1))));
  };
  return [f(0), f(8), f(4)];
}
function place(m, x, y, z) {  // origin + x * X + y * Y + z * Z
  return [m[0] + x * m[3] + y * m[6] + z * m[9], m[1] + x * m[4] + y * m[7] + z * m[10],
          m[2] + x * m[5] + y * m[8] + z * m[11]];
}
```

Groups it belongs to:

- The page of fg view: offline data blocks, two edge layers, colour modes, picking and the report panel: with [[Report and model are JSON in inert script blocks; the page needs no network and no libraries]], [[Colour by face (an edge shows the colours of its two faces in turns), by placed part, or by curve kind]], [[Click an edge the nearest piece within 7 pixels; shows its STEP entity, curve, faces and placed part]], [[Side panel from the inspect report status, model, units, bounding box, tolerance, drawing, not converted, diagnostics, parts, entity census]]
<!-- context:end -->

## Connections
- [[Never fail silently unsupported or malformed STEP entities are reported in the API and UI]] - `references` [INFERRED]
- [[R4 B-spline curves of edges are read as data, for drawing and measuring only]] - `references` [INFERRED]
- [[fgview_page.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/INFERRED #community/Community_124