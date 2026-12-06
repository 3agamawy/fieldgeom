---
source_file: "apps/fg/view_page.html"
type: "concept"
community: "Community 173"
location: "L582"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_173
---

# The read-out under the pointer: point, distance, error bound, status, and the part and face or the graph node that is nearest

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:582-606](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:582)

```html
  const s = sliceView.shown;
  if (!s) return null;
  const r = cam.rot, t = cam.target;
  const a = (px - canvas.clientWidth / 2) / cam.scale, b = -(py - canvas.clientHeight / 2) / cam.scale;
  const p0 = [0, 1, 2].map((c) => t[c] + a * r[c] + b * r[3 + c]);  // a point of the line of sight
  const back = [r[6], r[7], r[8]], n = cross(s.u, s.v);
  const along = n[0] * back[0] + n[1] * back[1] + n[2] * back[2];
  if (Math.abs(along) < 1e-6) return null;  // the plane is seen edge-on
  const k = ((s.origin[0] - p0[0]) * n[0] + (s.origin[1] - p0[1]) * n[1] + (s.origin[2] - p0[2]) * n[2]) / along;
  const q = [0, 1, 2].map((c) => p0[c] + k * back[c] - s.origin[c]);
  const x = q[0] * s.u[0] + q[1] * s.u[1] + q[2] * s.u[2], y = q[0] * s.v[0] + q[1] * s.v[1] + q[2] * s.v[2];
  const i = Math.round((x / s.width + 0.5) * (s.nx - 1)), j = Math.round((y / s.height + 0.5) * (s.ny - 1));
  return i < 0 || j < 0 || i >= s.nx || j >= s.ny ? null : { s, i, j };
}
// What the engine found at one sample: its own numbers, not the interpolated picture.
function showProbe(hit) {
  const box = $('slice-probe');
  box.textContent = '';
  delete document.body.dataset.fgProbe;
  if (!hit) {
    if (sliceView.shown) box.appendChild(el('div', 'Move the pointer over the slice to read a sample.', 'dim'));
    return;
  }
  const s = hit.s, k = hit.j * s.nx + hit.i;
  const x = -0.5 * s.width + hit.i * (s.width / (s.nx - 1)), y = -0.5 * s.height + hit.j * (s.height / (s.ny - 1));
```
<!-- context:end -->

## Connections
- [[F12 what fg probe prints value, side, error bound, status, gradient, the name of the surface, the closest point]] - `references` [INFERRED]
- [[Slices cuts through the field, evaluated by the engine when the page was written; every value is the engine's own number with all its bits, and the page only colours them]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_173