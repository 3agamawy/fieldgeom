---
source_file: "apps/fg/view_page.html"
type: "concept"
community: "Community 133"
location: "L460"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Community_133
---

# Side panel from the inspect report: status, model, units, bounding box, tolerance, drawing, not converted, diagnostics, parts, entity census

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:460-484](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:460)

```html
layout(location=1) in vec4 normal;
layout(location=2) in vec4 colour_in;
uniform mat4 view;
uniform mat3 turn;
out vec3 at, n, base;
void main() {
  at = point;
  n = turn * normal.xyz;
  base = colour_in.rgb;
  gl_Position = view * vec4(point, 1.0);
}`;
const SURFACE_FS = `#version 300 es
precision highp float;
in vec3 at, n, base;
uniform vec4 cut;
uniform float suspect;
out vec4 colour;
void main() {
  if (dot(cut.xyz, at) > cut.w) discard;
  vec3 m = normalize(gl_FrontFacing ? n : -n);
  float light = 0.34 + 0.50 * max(0.0, dot(m, normalize(vec3(-0.35, 0.55, 0.76)))) + 0.18 * max(0.0, m.z);
  vec3 c = base * light + 0.10 * pow(max(0.0, dot(m, normalize(vec3(-0.18, 0.29, 0.94)))), 30.0);
  if (suspect > 0.5 && mod(floor((gl_FragCoord.x + gl_FragCoord.y) / 4.0), 2.0) < 1.0) c = vec3(1.0, 0.25, 0.25);
  colour = vec4(c, 1.0);
}`;
```

Groups it belongs to:

- The page of fg view: offline data blocks, two edge layers, colour modes, picking and the report panel: with [[Report and model are JSON in inert script blocks; the page needs no network and no libraries]], [[Two layers of edge pieces drawn edges as polylines, and edges that cannot be drawn as a dashed red line between their ends]], [[Colour by face (an edge shows the colours of its two faces in turns), by placed part, or by curve kind]], [[Click an edge the nearest piece within 7 pixels; shows its STEP entity, curve, faces and placed part]]
<!-- context:end -->

## Connections
- [[P1.11 fg inspect and its stored reports, with bounding boxes in mm]] - `references` [INFERRED]
- [[R6 the JSON report has a fixed layout and is compared byte for byte with a stored copy]] - `references` [INFERRED]
- [[The inspection tool fg inspect file --json]] - `references` [INFERRED]
- [[fgview_page.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/INFERRED #community/Community_133