---
source_file: "apps/fg/view_page.html"
type: "concept"
community: "Diagnostic Severity"
location: "L543"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Diagnostic_Severity
---

# Not converted: deferred, unsupported and unknown entity types, each with its count

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:543-567](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:543)

```html
    const img = paintSlice(s, sliceView.layer);
    if (!sliceView.tex) sliceView.tex = gl.createTexture();
    gl.bindTexture(gl.TEXTURE_2D, sliceView.tex);
    gl.pixelStorei(gl.UNPACK_ALIGNMENT, 1);
    gl.texImage2D(gl.TEXTURE_2D, 0, gl.RGBA, img.w, img.h, 0, gl.RGBA, gl.UNSIGNED_BYTE, img.data);
    const filter = img.smooth ? gl.LINEAR : gl.NEAREST;
    gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MIN_FILTER, filter);
    gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MAG_FILTER, filter);
    gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_WRAP_S, gl.CLAMP_TO_EDGE);
    gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_WRAP_T, gl.CLAMP_TO_EDGE);
    sliceView.texel = [1 / img.w, 1 / img.h];
  }
  buildSliceLegend();
  showProbe(null);
  document.body.dataset.fgSlice = s ? s.axis + ' ' + sliceView.index + ' ' + sliceView.layer : 'off';
  document.body.dataset.fgSliceOpen = s ? String(notCertified(s)) : '0';
  draw();
}
function drawSlice(m) {  // called by draw() before the edges
  const s = sliceView.shown;
  if (!s || !sliceProgram || !sliceView.tex) return;
  gl.useProgram(sliceProgram);
  gl.enable(gl.BLEND);
  gl.blendFunc(gl.SRC_ALPHA, gl.ONE_MINUS_SRC_ALPHA);
  gl.bindVertexArray(sliceVao);
```
<!-- context:end -->

## Connections
- [[Entity groups and their treatment read, recognized for P5, unsupported, ignored by design]] - `references` [INFERRED]
- [[Never fail silently unsupported or malformed STEP entities are reported in the API and UI]] - `references` [INFERRED]
- [[S8 an importer cannot skip an entity silently used + ignored + reported must add up]] - `references` [INFERRED]
- [[fgview_page.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/INFERRED #community/Diagnostic_Severity