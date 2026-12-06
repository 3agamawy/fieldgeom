---
source_file: "apps/fg/view_page.html"
type: "concept"
community: "Community 166"
location: "L437"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_166
---

# A distance is drawn only between four certified samples; a value that is not certified is the engine's guess and is drawn chequered

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:435-459](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:435)

```html
// The picture of one slice in one layer, as RGBA bytes. Distances and bounds are drawn four
// pixels to a cell and interpolated between the samples; faces and statuses one pixel a sample.
// A distance is drawn only between four certified samples. A value that is not certified is the
// engine's guess, and a guess painted in the colours of an answer would be read as one.
function paintSlice(s, layer) {
  const smooth = layer === 'distance' || layer === 'bound';
  const up = smooth ? 4 : 1;
  const w = (s.nx - 1) * up + 1, h = (s.ny - 1) * up + 1;
  const data = new Uint8Array(w * h * 4);
  const line = 0.6 * (s.width / (s.nx - 1)) / up;  // mm: a contour line is about a pixel wide
  for (let py = 0; py < h; ++py) {
    const gy = py / up, j = Math.min(s.ny - 2, Math.floor(gy)), fy = gy - j;
    for (let px = 0; px < w; ++px) {
      const gx = px / up, i = Math.min(s.nx - 2, Math.floor(gx)), fx = gx - i;
      const k00 = j * s.nx + i, k10 = k00 + 1, k01 = k00 + s.nx, k11 = k01 + 1;
      const near = fy < 0.5 ? (fx < 0.5 ? k00 : k10) : (fx < 0.5 ? k01 : k11);
      let c;
      if (layer === 'distance' && (s.status[k00] | s.status[k10] | s.status[k01] | s.status[k11])) {
        c = CHEQUER(px, py);
      } else if (layer === 'distance') {
        const d = (s.value[k00] * (1 - fx) + s.value[k10] * fx) * (1 - fy) +
                  (s.value[k01] * (1 - fx) + s.value[k11] * fx) * fy;
        const t = Math.sqrt(Math.min(1, Math.abs(d) / sliceReach));
        c = d < 0 ? mix(INSIDE[0], INSIDE[1], t) : mix(OUTSIDE[0], OUTSIDE[1], t);
        const f = Math.abs(d) / sliceStep;
```
<!-- context:end -->

## Connections
- [[A slice has four layers distance with contour lines, nearest surface, error bound, and status (certified, bound-only, unknown)]] - `references` [EXTRACTED]
- [[F18 the view page draws a distance only between four certified samples; elsewhere the slice is chequered, the legend counts those samples and the read-out calls the number a guess]] - `rationale_for` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_166