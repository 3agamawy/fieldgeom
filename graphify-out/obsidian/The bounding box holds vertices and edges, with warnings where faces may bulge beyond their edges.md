---
source_file: "apps/fg/view_page.html"
type: "concept"
community: "Community 193"
location: "L481"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_193
---

# The bounding box holds vertices and edges, with warnings where faces may bulge beyond their edges

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:481-505](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:481)

```html
const SLICE_VS = `#version 300 es
uniform mat4 view;
uniform vec3 origin, su, sv;
uniform vec2 texel;
out vec2 uv;
void main() {
  vec2 c = vec2(float(gl_VertexID & 1), float(gl_VertexID >> 1));
  uv = 0.5 * texel + c * (1.0 - texel);  // the corner samples sit on the corners of the plane
  gl_Position = view * vec4(origin + (c.x - 0.5) * su + (c.y - 0.5) * sv, 1.0);
}`;
const SLICE_FS = `#version 300 es
precision mediump float;
uniform sampler2D tex;
in vec2 uv;
out vec4 colour;
void main() { colour = vec4(texture(tex, uv).rgb, 0.94); }`;
const slicesOf = (axis) => sliceData.list.filter((s) => s.axis === axis);
function swatch(box, rgb, text) {
  const d = el('div'), s = el('span', null, 'sw');
  s.style.background = 'rgb(' + rgb.map(Math.round).join(',') + ')';
  d.appendChild(s);
  d.appendChild(el('span', text));
  box.appendChild(d);
}
function buildSliceLegend() {
```
<!-- context:end -->

## Connections
- [[R5 bounding boxes hold vertices and edges; faces that can bulge beyond their edges are counted, not guessed]] - `semantically_similar_to` [INFERRED]
- [[fgview_page.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_193