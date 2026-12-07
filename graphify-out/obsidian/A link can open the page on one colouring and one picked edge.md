---
source_file: "apps/fg/view_page.html"
type: "concept"
community: "Community 133"
location: "L687"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_133
---

# A link can open the page on one colouring and one picked edge

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:687-711](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:687)

```html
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
        if (sideAt(s, k00) === null || sideAt(s, k10) === null || sideAt(s, k01) === null || sideAt(s, k11) === null) {
          c = CHEQUER(px, py);
        } else {
          const d = (s.value[k00] * (1 - fx) + s.value[k10] * fx) * (1 - fy) +
                    (s.value[k01] * (1 - fx) + s.value[k11] * fx) * fy;
          const flat = (s.status[k00] | s.status[k10] | s.status[k01] | s.status[k11]) > 1;
          const tone = flat ? mix(...(d < 0 ? INSIDE : OUTSIDE), 0.5) : distanceColour(d);
          c = mix(tone, [20, 23, 28], ((px >> 2) + (py >> 2)) % 2 ? 0.5 : 0.12);
        }
      } else if (layer === 'distance') {
        const d = (s.value[k00] * (1 - fx) + s.value[k10] * fx) * (1 - fy) +
                  (s.value[k01] * (1 - fx) + s.value[k11] * fx) * fy;
        c = distanceColour(d);
        const f = Math.abs(d) / sliceStep;
```
<!-- context:end -->

## Connections
- [[A link can open the page on one slice, one layer and one probed sample]] - `references` [EXTRACTED]
- [[Click an edge the nearest piece within 7 pixels; shows its STEP entity, curve, faces and placed part]] - `conceptually_related_to` [EXTRACTED]
- [[fgview_page.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_133