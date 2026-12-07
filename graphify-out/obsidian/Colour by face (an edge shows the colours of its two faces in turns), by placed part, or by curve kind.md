---
source_file: "apps/fg/view_page.html"
type: "concept"
community: "Community 11"
location: "L163"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_11
---

# Colour by face (an edge shows the colours of its two faces in turns), by placed part, or by curve kind

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:163-169](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:163)

```html
  };
  return [f(0), f(8), f(4)];
}
function place(m, x, y, z) {  // origin + x * X + y * Y + z * Z
  return [m[0] + x * m[3] + y * m[6] + z * m[9], m[1] + x * m[4] + y * m[7] + z * m[10],
          m[2] + x * m[5] + y * m[8] + z * m[11]];
}
```

Groups it belongs to:

- The page of fg view: offline data blocks, two edge layers, colour modes, picking and the report panel: with [[Report and model are JSON in inert script blocks; the page needs no network and no libraries]], [[Two layers of edge pieces drawn edges as polylines, and edges that cannot be drawn as a dashed red line between their ends]], [[Click an edge the nearest piece within 7 pixels; shows its STEP entity, curve, faces and placed part]], [[Side panel from the inspect report status, model, units, bounding box, tolerance, drawing, not converted, diagnostics, parts, entity census]]
<!-- context:end -->

## Connections
- [[Persistent identity (patch_id) each surface patch maps back to its face and assembly instance]] - `references` [INFERRED]
- [[fgview_page.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_11