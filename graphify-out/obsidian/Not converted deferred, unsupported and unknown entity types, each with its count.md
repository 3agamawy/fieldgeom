---
source_file: "apps/fg/view_page.html"
type: "concept"
community: "Community 11"
location: "L543"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Community_11
---

# Not converted: deferred, unsupported and unknown entity types, each with its count

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:543-567](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:543)

```html
  const h = Math.max(1, Math.round(canvas.clientHeight * dpr));
  if (canvas.width !== w || canvas.height !== h) { canvas.width = w; canvas.height = h; }
  gl.viewport(0, 0, w, h);
  gl.clearColor(20 / 255, 23 / 255, 28 / 255, 1);
  gl.clear(gl.COLOR_BUFFER_BIT | gl.DEPTH_BUFFER_BIT | gl.STENCIL_BUFFER_BIT);
  gl.disable(gl.DEPTH_TEST);
  gl.useProgram(program);
  // Parallel projection: view = scale * rot * (p - target), in clip coordinates.
  const r = cam.rot, t = cam.target;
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
```
<!-- context:end -->

## Connections
- [[Entity groups and their treatment read, recognized for P5, unsupported, ignored by design]] - `references` [INFERRED]
- [[Never fail silently unsupported or malformed STEP entities are reported in the API and UI]] - `references` [INFERRED]
- [[S8 an importer cannot skip an entity silently used + ignored + reported must add up]] - `references` [INFERRED]
- [[fgview_page.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/INFERRED #community/Community_11