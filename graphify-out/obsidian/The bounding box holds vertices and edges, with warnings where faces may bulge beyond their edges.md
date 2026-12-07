---
source_file: "apps/fg/view_page.html"
type: "concept"
community: "Community 225"
location: "L490"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_225
---

# The bounding box holds vertices and edges, with warnings where faces may bulge beyond their edges

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:490-514](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:490)

```html
}
function setupSurface() {
  surface.vao = gl.createVertexArray();
  gl.bindVertexArray(surface.vao);
  const attribute = (loc, data, size, type, usage) => {
    const buffer = gl.createBuffer();
    gl.bindBuffer(gl.ARRAY_BUFFER, buffer);
    gl.bufferData(gl.ARRAY_BUFFER, data, usage);
    gl.enableVertexAttribArray(loc);
    gl.vertexAttribPointer(loc, size, type, type !== gl.FLOAT, 0, 0);
    return buffer;
  };
  attribute(0, surface.point, 3, gl.FLOAT, gl.STATIC_DRAW);
  attribute(1, surface.normal, 4, gl.BYTE, gl.STATIC_DRAW);
  surface.colour = new Uint8Array(surface.patch.length * 4);
  surface.colourBuffer = attribute(2, surface.colour, 4, gl.UNSIGNED_BYTE, gl.DYNAMIC_DRAW);
  gl.bindBuffer(gl.ELEMENT_ARRAY_BUFFER, gl.createBuffer());
  gl.bufferData(gl.ELEMENT_ARRAY_BUFFER, surface.index, gl.STATIC_DRAW);
  gl.bindVertexArray(null);
}
const PLAIN = [178, 188, 200];
function colourSurface(mode) {
  const instances = new Map(model.instances.map((inst, i) => [inst.path, i]));
  const of = sliceData.patches.map((patch, i) => {
    if (i === surface.picked && i > 0) return [255, 196, 70];
```
<!-- context:end -->

## Connections
- [[R5 bounding boxes hold vertices and edges; faces that can bulge beyond their edges are counted, not guessed]] - `semantically_similar_to` [INFERRED]
- [[fgview_page.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_225