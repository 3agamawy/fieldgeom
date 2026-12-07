---
source_file: "apps/fg/view_page.html"
type: "concept"
community: "Community 162"
location: "L396"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Community_162
---

# Slices: cuts through the field, evaluated by the engine when the page was written; every value is the engine's own number with all its bits, and the page only colours them

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:396-420](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:396)

```html
  gl.bindVertexArray(layer.vao);
  const quad = gl.createBuffer();
  gl.bindBuffer(gl.ARRAY_BUFFER, quad);
  gl.bufferData(gl.ARRAY_BUFFER, new Float32Array([0, -1, 0, 1, 1, -1, 1, 1]), gl.STATIC_DRAW);
  gl.enableVertexAttribArray(0);
  gl.vertexAttribPointer(0, 2, gl.FLOAT, false, 0, 0);
  layer.geoBuffer = gl.createBuffer();
  gl.bindBuffer(gl.ARRAY_BUFFER, layer.geoBuffer);
  gl.bufferData(gl.ARRAY_BUFFER, layer.geo, gl.STATIC_DRAW);
  [[1, 3, 0], [2, 3, 12], [3, 2, 24]].forEach(([loc, size, offset]) => {
    gl.enableVertexAttribArray(loc);
    gl.vertexAttribPointer(loc, size, gl.FLOAT, false, 32, offset);
    gl.vertexAttribDivisor(loc, 1);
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
```
<!-- context:end -->

## Connections
- [[A slice has four layers distance with contour lines, nearest surface, error bound, and status (certified, bound-only, unknown)]] - `references` [EXTRACTED]
- [[F13 slices in fg view 5 planes per axis by default, 81 samples on the longer side, reaching 15% beyond the model]] - `references` [INFERRED]
- [[P2 criterion 24 every sampled slice value equals the probe at the same point, bit for bit]] - `references` [INFERRED]
- [[The read-out under the pointer point, distance, error bound, status, and the part and face or the graph node that is nearest]] - `references` [EXTRACTED]
- [[plan_slices()]] - `shares_data_with` [INFERRED]

#graphify/concept #graphify/INFERRED #community/Community_162