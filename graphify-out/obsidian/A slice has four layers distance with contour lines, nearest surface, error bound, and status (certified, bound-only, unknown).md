---
source_file: "apps/fg/view_page.html"
type: "concept"
community: "Community 162"
location: "L421"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_162
---

# A slice has four layers: distance with contour lines, nearest surface, error bound, and status (certified, bound-only, unknown)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:421-445](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:421)

```html
  gl.bindBuffer(gl.ARRAY_BUFFER, layer.colBuffer);
  gl.bufferData(gl.ARRAY_BUFFER, layer.col, gl.DYNAMIC_DRAW);
}
// The shaded surface. `cut` takes away the half of the part in front of the shown slice.
const SURFACE_VS = `#version 300 es
layout(location=0) in vec3 point;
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
```
<!-- context:end -->

## Connections
- [[A distance is drawn only between four certified samples; a value that is not certified is the engine's guess and is drawn chequered]] - `references` [EXTRACTED]
- [[Slices cuts through the field, evaluated by the engine when the page was written; every value is the engine's own number with all its bits, and the page only colours them]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_162