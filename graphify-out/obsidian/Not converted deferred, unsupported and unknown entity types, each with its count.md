---
source_file: "apps/fg/view_page.html"
type: "concept"
community: "Community 133"
location: "L543"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Community_133
---

# Not converted: deferred, unsupported and unknown entity types, each with its count

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:543-567](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:543)

```html
  gl.uniformMatrix3fv(surfaceUniforms.turn, false, [r[0], r[3], r[6], r[1], r[4], r[7], r[2], r[5], r[8]]);
  gl.uniform4fv(surfaceUniforms.cut, cut);
  gl.bindVertexArray(surface.vao);
  const all = surface.index.length, good = all - 3 * surface.suspect;
  gl.enable(gl.DEPTH_TEST);
  gl.depthFunc(gl.LEQUAL);
  gl.uniform1f(surfaceUniforms.suspect, 0);
  gl.drawElements(gl.TRIANGLES, good, gl.UNSIGNED_INT, 0);
  if (good < all) {
    gl.uniform1f(surfaceUniforms.suspect, 1);
    gl.drawElements(gl.TRIANGLES, all - good, gl.UNSIGNED_INT, 4 * good);
  }
  if (sliceView.shown) {
    // The field on its plane, in its place among the faces: what stands in front of it hides it.
    drawSlice(m);
  } else if (cutting() && capProgram && towardsViewer(cut) > 0) {
    // The cut face, hatched. Where the cut goes through material, an odd number of surfaces lies
    // behind it. Seen from the other side the cut face is hidden by the part itself.
    gl.disable(gl.DEPTH_TEST);
    gl.enable(gl.STENCIL_TEST);
    gl.stencilFunc(gl.ALWAYS, 0, 1);
    gl.stencilOp(gl.KEEP, gl.KEEP, gl.INVERT);
    gl.colorMask(false, false, false, false);
    gl.drawElements(gl.TRIANGLES, all, gl.UNSIGNED_INT, 0);
    gl.colorMask(true, true, true, true);
```
<!-- context:end -->

## Connections
- [[Entity groups and their treatment read, recognized for P5, unsupported, ignored by design]] - `references` [INFERRED]
- [[Never fail silently unsupported or malformed STEP entities are reported in the API and UI]] - `references` [INFERRED]
- [[S8 an importer cannot skip an entity silently used + ignored + reported must add up]] - `references` [INFERRED]
- [[fgview_page.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/INFERRED #community/Community_133