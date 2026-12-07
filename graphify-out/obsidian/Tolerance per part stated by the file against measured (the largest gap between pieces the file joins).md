---
source_file: "apps/fg/view_page.html"
type: "concept"
community: "Community 26"
location: "L509"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Community_26
---

# Tolerance per part: stated by the file against measured (the largest gap between pieces the file joins)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:509-533](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:509)

```html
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
    // Where the cut goes through material, an odd number of surfaces lies behind it.
    gl.disable(gl.DEPTH_TEST);
    gl.enable(gl.STENCIL_TEST);
    gl.stencilFunc(gl.ALWAYS, 0, 1);
    gl.stencilOp(gl.KEEP, gl.KEEP, gl.INVERT);
    gl.colorMask(false, false, false, false);
    gl.drawElements(gl.TRIANGLES, all, gl.UNSIGNED_INT, 0);
    gl.colorMask(true, true, true, true);
    gl.stencilFunc(gl.EQUAL, 1, 1);
    gl.stencilOp(gl.KEEP, gl.KEEP, gl.KEEP);
    gl.enable(gl.DEPTH_TEST);
    gl.depthFunc(gl.ALWAYS);
    drawSlice(m);
    gl.disable(gl.STENCIL_TEST);
```
<!-- context:end -->

## Connections
- [[N11 the tolerance of a file is measured at import and 2 x tau is part of every error bound]] - `references` [INFERRED]
- [[The tolerance of the file is measured on import and 2 x tau is part of every error bound]] - `references` [INFERRED]
- [[fgview_page.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/INFERRED #community/Community_26