---
source_file: "apps/fg/view_page.html"
type: "concept"
community: "Community 127"
location: "L529"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Community_127
---

# Not converted: deferred, unsupported and unknown entity types, each with its count

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:529-553](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:529)

```html
  showProbe(null);
  document.body.dataset.fgSlice = s ? s.axis + ' ' + sliceView.index + ' ' + sliceView.layer : 'off';
  draw();
}
function drawSlice(m) {  // called by draw() before the edges
  const s = sliceView.shown;
  if (!s || !sliceProgram || !sliceView.tex) return;
  gl.useProgram(sliceProgram);
  gl.enable(gl.BLEND);
  gl.blendFunc(gl.SRC_ALPHA, gl.ONE_MINUS_SRC_ALPHA);
  gl.bindVertexArray(sliceVao);
  gl.activeTexture(gl.TEXTURE0);
  gl.bindTexture(gl.TEXTURE_2D, sliceView.tex);
  gl.uniform1i(sliceUniforms.tex, 0);
  gl.uniformMatrix4fv(sliceUniforms.view, false, m);
  gl.uniform3fv(sliceUniforms.origin, s.origin);
  gl.uniform3fv(sliceUniforms.su, s.u.map((c) => c * s.width));
  gl.uniform3fv(sliceUniforms.sv, s.v.map((c) => c * s.height));
  gl.uniform2fv(sliceUniforms.texel, sliceView.texel);
  gl.drawArrays(gl.TRIANGLE_STRIP, 0, 4);
  gl.disable(gl.BLEND);
  gl.bindVertexArray(null);
}
// The sample of the shown slice that lies under a point of the screen, or null.
function sliceAt(px, py) {
```
<!-- context:end -->

## Connections
- [[Entity groups and their treatment read, recognized for P5, unsupported, ignored by design]] - `references` [INFERRED]
- [[Never fail silently unsupported or malformed STEP entities are reported in the API and UI]] - `references` [INFERRED]
- [[S8 an importer cannot skip an entity silently used + ignored + reported must add up]] - `references` [INFERRED]
- [[fgview_page.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/INFERRED #community/Community_127