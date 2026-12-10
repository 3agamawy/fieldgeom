---
source_file: "apps/fg/view_page.html"
type: "concept"
community: "Community 350"
location: "L597"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_350
---

# The read-out under the pointer: point, distance, error bound, status, and the part and face or the graph node that is nearest

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:597-621](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:597)

```html
  const sx = 2 * cam.scale * dpr / w, sy = 2 * cam.scale * dpr / h, sz = 1 / (4 * cam.radius + 1e-9);
  const m = new Float32Array(16);
  for (let c = 0; c < 3; ++c) {
    m[c * 4] = sx * r[c]; m[c * 4 + 1] = sy * r[3 + c]; m[c * 4 + 2] = -sz * r[6 + c];
  }
  for (let row = 0; row < 3; ++row) {
    m[12 + row] = -(m[row] * t[0] + m[4 + row] * t[1] + m[8 + row] * t[2]);
  }
  m[13] -= 2 * cam.shift * dpr / h;
  m[15] = 1;
  const cut = cutPlane(), solid = surface && surface.visible && surfaceProgram;
  if (solid) drawSurface(m, cut); else drawSlice(m);  // first, so that the edges stand on it
  gl.useProgram(program);
  gl.uniform4fv(uniforms.cut, cut);
  gl.uniform1f(uniforms.nearer, solid ? 0.0015 : 0);
  gl.uniformMatrix4fv(uniforms.view, false, m);
  gl.uniform2f(uniforms.half_size, w / 2, h / 2);
  gl.uniform1f(uniforms.px_per_mm, cam.scale * dpr);
  const pass = (layer, width, dash, force) => {
    if (!layer.count) return;
    gl.bindVertexArray(layer.vao);
    gl.uniform1f(uniforms.width, width * dpr);
    gl.uniform1f(uniforms.dash, dash * dpr);
    gl.uniform4fv(uniforms.force, force);
    gl.drawArraysInstanced(gl.TRIANGLE_STRIP, 0, 4, layer.count);
```
<!-- context:end -->

## Connections
- [[F12 what fg probe prints value, side, error bound, status, gradient, the name of the surface, the closest point]] - `references` [INFERRED]
- [[Slices cuts through the field, evaluated by the engine when the page was written; every value is the engine's own number with all its bits, and the page only colours them]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_350