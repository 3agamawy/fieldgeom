---
source_file: "apps/fg/view_page.html"
type: "concept"
community: "Community 124"
location: "L362"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_124
---

# Click an edge: the nearest piece within 7 pixels; shows its STEP entity, curve, faces and placed part

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:362-381](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:362)

```html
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
    gl.uniform4fv(uniforms.force, force);
    gl.drawArraysInstanced(gl.TRIANGLE_STRIP, 0, 4, layer.count);
  };
  if (layers.edges.visible) pass(layers.edges, 1.6, 9, [0, 0, 0, 0]);
  if (layers.chords.visible) pass(layers.chords, 1.6, 4, [0, 0, 0, 0]);
  if (picked && picked.count) pass(picked, 4.5, 9, [1, 1, 1, 0.55]);
  gl.bindVertexArray(null);
}
```

Groups it belongs to:

- The page of fg view: offline data blocks, two edge layers, colour modes, picking and the report panel: with [[Report and model are JSON in inert script blocks; the page needs no network and no libraries]], [[Two layers of edge pieces drawn edges as polylines, and edges that cannot be drawn as a dashed red line between their ends]], [[Colour by face (an edge shows the colours of its two faces in turns), by placed part, or by curve kind]], [[Side panel from the inspect report status, model, units, bounding box, tolerance, drawing, not converted, diagnostics, parts, entity census]]
<!-- context:end -->

## Connections
- [[A link can open the page on one colouring and one picked edge]] - `conceptually_related_to` [EXTRACTED]
- [[Every item keeps the id and type of its STEP entity (SourceRef)]] - `references` [INFERRED]
- [[The browser draws and does not compute geometry picking and probing are ray casts in the engine]] - `conceptually_related_to` [INFERRED]
- [[fgview_page.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_124