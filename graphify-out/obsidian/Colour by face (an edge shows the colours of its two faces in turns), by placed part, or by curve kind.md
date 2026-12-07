---
source_file: "apps/fg/view_page.html"
type: "concept"
community: "Community 133"
location: "L163"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_133
---

# Colour by face (an edge shows the colours of its two faces in turns), by placed part, or by curve kind

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:163-167](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:163)

```html
function unpack(text) {
  const s = atob(text), out = new Uint8Array(s.length);
  for (let i = 0; i < s.length; ++i) out[i] = s.charCodeAt(i);
  return out;
}
```

Groups it belongs to:

- The page of fg view: offline data blocks, two edge layers, colour modes, picking and the report panel: with [[Report and model are JSON in inert script blocks; the page needs no network and no libraries]], [[Two layers of edge pieces drawn edges as polylines, and edges that cannot be drawn as a dashed red line between their ends]], [[Click an edge the nearest piece within 7 pixels; shows its STEP entity, curve, faces and placed part]], [[Side panel from the inspect report status, model, units, bounding box, tolerance, drawing, not converted, diagnostics, parts, entity census]]
<!-- context:end -->

## Connections
- [[Persistent identity (patch_id) each surface patch maps back to its face and assembly instance]] - `references` [INFERRED]
- [[fgview_page.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_133