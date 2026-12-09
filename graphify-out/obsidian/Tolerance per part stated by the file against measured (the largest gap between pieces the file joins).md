---
source_file: "apps/fg/view_page.html"
type: "concept"
community: "Community 204"
location: "L509"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Community_204
---

# Tolerance per part: stated by the file against measured (the largest gap between pieces the file joins)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:509-533](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:509)

```html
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
    if (mode === 'face') return mix(PLAIN, hue(i), 0.6);
    if (mode === 'instance' && patch && instances.has(patch.path)) return mix(PLAIN, hue(instances.get(patch.path)), 0.6);
    return PLAIN;
  });
  surface.patch.forEach((p, i) => { surface.colour.set(of[p], 4 * i); });
  gl.bindBuffer(gl.ARRAY_BUFFER, surface.colourBuffer);
  gl.bufferData(gl.ARRAY_BUFFER, surface.colour, gl.DYNAMIC_DRAW);
}
// The cross-section: the shaded part is cut open on the picked plane, and one half is taken away.
// Which half is chosen when the cross-section is switched on, when the axis changes and by
// "Flip side". It never follows the camera: a part that changed sides while it was turned could
// not be looked at from behind.
const cutting = () => Boolean(sliceView.section && sliceView.plane && surface && surface.visible);
const towardsViewer = (n) => n[0] * cam.rot[6] + n[1] * cam.rot[7] + n[2] * cam.rot[8];
```
<!-- context:end -->

## Connections
- [[N11 the tolerance of a file is measured at import and 2 x tau is part of every error bound]] - `references` [INFERRED]
- [[The tolerance of the file is measured on import and 2 x tau is part of every error bound]] - `references` [INFERRED]
- [[fgview_page.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/INFERRED #community/Community_204