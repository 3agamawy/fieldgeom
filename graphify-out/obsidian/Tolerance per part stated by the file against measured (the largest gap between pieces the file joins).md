---
source_file: "apps/fg/view_page.html"
type: "concept"
community: "Product Readiness and Identity"
location: "L500"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Product_Readiness_and_Identity
---

# Tolerance per part: stated by the file against measured (the largest gap between pieces the file joins)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:500-524](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:500)

```html
    for (const st of s.status) n[Math.min(2, st)] += 1;
    STATUS.forEach((name, k) => swatch(box, STATUS_COLOUR[k], name + ':  ' + n[k]));
  } else {
    box.appendChild(el('div', 'One colour per nearest face and placement: ' + new Set(s.patch).size + ' in this slice.', 'dim'));
  }
}
function showSlice() {  // after a change of axis, position or layer
  const list = slicesOf(sliceView.axis);
  sliceView.index = Math.max(0, Math.min(list.length - 1, sliceView.index));
  const s = sliceView.shown = list[sliceView.index] || null;
  const slider = $('slice-at');
  slider.max = String(Math.max(0, list.length - 1));
  slider.value = String(sliceView.index);
  slider.disabled = list.length < 2;
  $('slice-pos').textContent = s ? s.axis + ' = ' + fmt(s.at) + ' mm' : '';
  if (s && gl && sliceProgram) {
    const img = paintSlice(s, sliceView.layer);
    if (!sliceView.tex) sliceView.tex = gl.createTexture();
    gl.bindTexture(gl.TEXTURE_2D, sliceView.tex);
    gl.pixelStorei(gl.UNPACK_ALIGNMENT, 1);
    gl.texImage2D(gl.TEXTURE_2D, 0, gl.RGBA, img.w, img.h, 0, gl.RGBA, gl.UNSIGNED_BYTE, img.data);
    const filter = img.smooth ? gl.LINEAR : gl.NEAREST;
    gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MIN_FILTER, filter);
    gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MAG_FILTER, filter);
    gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_WRAP_S, gl.CLAMP_TO_EDGE);
```
<!-- context:end -->

## Connections
- [[N11 the tolerance of a file is measured at import and 2 x tau is part of every error bound]] - `references` [INFERRED]
- [[The tolerance of the file is measured on import and 2 x tau is part of every error bound]] - `references` [INFERRED]
- [[fgview_page.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/INFERRED #community/Product_Readiness_and_Identity