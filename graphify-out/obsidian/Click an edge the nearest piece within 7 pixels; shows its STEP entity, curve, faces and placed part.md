---
source_file: "apps/fg/view_page.html"
type: "concept"
community: "Community 11"
location: "L362"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_11
---

# Click an edge: the nearest piece within 7 pixels; shows its STEP entity, curve, faces and placed part

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:362-377](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:362)

```html
void main() {
  vec4 pa = view * vec4(a, 1.0);
  vec4 pb = view * vec4(b, 1.0);
  vec2 dir = (pb.xy - pa.xy) * half_size;
  float len = length(dir);
  vec2 normal = len > 1e-6 ? vec2(-dir.y, dir.x) / len : vec2(0.0, 1.0);
  vec2 lengthwise = len > 1e-6 ? dir / len : vec2(1.0, 0.0);
  vec4 p = mix(pa, pb, corner.x);
  p.xy += (normal * corner.y + lengthwise * (corner.x * 2.0 - 1.0)) * width * 0.5 / half_size;
  p.z -= nearer;  // a line lies on the surface: it is drawn a little in front of it
  gl_Position = p;
  at = mix(a, b, corner.x);
  col_a = colourA.rgb;
  col_b = colourB.rgb;
  run = mix(along.x, along.y, corner.x) * px_per_mm;
}`;
```

Groups it belongs to:

- The page of fg view: offline data blocks, two edge layers, colour modes, picking and the report panel: with [[Report and model are JSON in inert script blocks; the page needs no network and no libraries]], [[Two layers of edge pieces drawn edges as polylines, and edges that cannot be drawn as a dashed red line between their ends]], [[Colour by face (an edge shows the colours of its two faces in turns), by placed part, or by curve kind]], [[Side panel from the inspect report status, model, units, bounding box, tolerance, drawing, not converted, diagnostics, parts, entity census]]
<!-- context:end -->

## Connections
- [[A link can open the page on one colouring and one picked edge]] - `conceptually_related_to` [EXTRACTED]
- [[Every item keeps the id and type of its STEP entity (SourceRef)]] - `references` [INFERRED]
- [[The browser draws and does not compute geometry picking and probing are ray casts in the engine]] - `conceptually_related_to` [INFERRED]
- [[fgview_page.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_11