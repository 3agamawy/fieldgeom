---
source_file: "apps/fg/view_page.html"
type: "concept"
community: "Community 162"
location: "L437"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_162
---

# A distance is drawn only between four certified samples; a value that is not certified is the engine's guess and is drawn chequered

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:437-461](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:437)

```html
  });
  layer.colBuffer = gl.createBuffer();
  gl.bindBuffer(gl.ARRAY_BUFFER, layer.colBuffer);
  gl.bufferData(gl.ARRAY_BUFFER, layer.col, gl.DYNAMIC_DRAW);
  [[4, 0], [5, 4]].forEach(([loc, offset]) => {
    gl.enableVertexAttribArray(loc);
    gl.vertexAttribPointer(loc, 4, gl.UNSIGNED_BYTE, true, 8, offset);
    gl.vertexAttribDivisor(loc, 1);
  });
  gl.bindVertexArray(null);
}
function uploadColours(layer) {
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
```
<!-- context:end -->

## Connections
- [[A slice has four layers distance with contour lines, nearest surface, error bound, and status (certified, bound-only, unknown)]] - `references` [EXTRACTED]
- [[F18 the view page draws a distance only between four certified samples; elsewhere the slice is chequered, the legend counts those samples and the read-out calls the number a guess]] - `rationale_for` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_162