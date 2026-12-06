---
source_file: "apps/fg/view_page.html"
type: "concept"
community: "Assembly Representation Mapping"
location: "L362"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Assembly_Representation_Mapping
---

# Click an edge: the nearest piece within 7 pixels; shows its STEP entity, curve, faces and placed part

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:362-386](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:362)

```html
  gl.clearColor(20 / 255, 23 / 255, 28 / 255, 1);
  gl.clear(gl.COLOR_BUFFER_BIT);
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
  m[15] = 1;
  drawSlice(m);  // first, so that the edges stand on it
  gl.useProgram(program);
  gl.uniformMatrix4fv(uniforms.view, false, m);
  gl.uniform2f(uniforms.half_size, w / 2, h / 2);
  gl.uniform1f(uniforms.px_per_mm, cam.scale * dpr);
  const pass = (layer, width, dash, force) => {
    if (!layer.count) return;
    gl.bindVertexArray(layer.vao);
    gl.uniform1f(uniforms.width, width * dpr);
    gl.uniform1f(uniforms.dash, dash * dpr);
```

Groups it belongs to:

- The page of fg view: offline data blocks, two edge layers, colour modes, picking and the report panel: with [[Report and model are JSON in inert script blocks; the page needs no network and no libraries]], [[Two layers of edge pieces drawn edges as polylines, and edges that cannot be drawn as a dashed red line between their ends]], [[Colour by face (an edge shows the colours of its two faces in turns), by placed part, or by curve kind]], [[Side panel from the inspect report status, model, units, bounding box, tolerance, drawing, not converted, diagnostics, parts, entity census]]
<!-- context:end -->

## Connections
- [[A link can open the page on one colouring and one picked edge]] - `conceptually_related_to` [EXTRACTED]
- [[Every item keeps the id and type of its STEP entity (SourceRef)]] - `references` [INFERRED]
- [[The browser draws and does not compute geometry picking and probing are ray casts in the engine]] - `conceptually_related_to` [INFERRED]
- [[fgview_page.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Assembly_Representation_Mapping