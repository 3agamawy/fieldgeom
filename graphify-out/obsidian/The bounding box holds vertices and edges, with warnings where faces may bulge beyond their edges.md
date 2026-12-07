---
source_file: "apps/fg/view_page.html"
type: "concept"
community: "Community 55"
location: "L490"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_55
---

# The bounding box holds vertices and edges, with warnings where faces may bulge beyond their edges

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:490-514](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:490)

```html
  });
  surface.patch.forEach((p, i) => { surface.colour.set(of[p], 4 * i); });
  gl.bindBuffer(gl.ARRAY_BUFFER, surface.colourBuffer);
  gl.bufferData(gl.ARRAY_BUFFER, surface.colour, gl.DYNAMIC_DRAW);
}
// What the shown slice takes away of the part: the half in front of it.
function cutPlane() {
  const s = sliceView.shown;
  if (!s || !surface || !surface.visible) return [0, 0, 0, 1];
  let n = cross(s.u, s.v);
  if (n[0] * cam.rot[6] + n[1] * cam.rot[7] + n[2] * cam.rot[8] < 0) n = n.map((c) => -c);
  return [...n, n[0] * s.origin[0] + n[1] * s.origin[1] + n[2] * s.origin[2]];
}
function drawSurface(m, cut) {
  gl.useProgram(surfaceProgram);
  gl.uniformMatrix4fv(surfaceUniforms.view, false, m);
  const r = cam.rot;
  gl.uniformMatrix3fv(surfaceUniforms.turn, false, [r[0], r[3], r[6], r[1], r[4], r[7], r[2], r[5], r[8]]);
  gl.uniform4fv(surfaceUniforms.cut, cut);
  gl.bindVertexArray(surface.vao);
  const all = surface.index.length, good = all - 3 * surface.suspect;
  gl.enable(gl.DEPTH_TEST);
  gl.depthFunc(gl.LEQUAL);
  gl.uniform1f(surfaceUniforms.suspect, 0);
  gl.drawElements(gl.TRIANGLES, good, gl.UNSIGNED_INT, 0);
```
<!-- context:end -->

## Connections
- [[R5 bounding boxes hold vertices and edges; faces that can bulge beyond their edges are counted, not guessed]] - `semantically_similar_to` [INFERRED]
- [[fgview_page.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_55