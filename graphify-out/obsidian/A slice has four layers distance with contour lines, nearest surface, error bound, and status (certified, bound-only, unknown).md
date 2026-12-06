---
source_file: "apps/fg/view_page.html"
type: "concept"
community: "Community 173"
location: "L419"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_173
---

# A slice has four layers: distance with contour lines, nearest surface, error bound, and status (certified, bound-only, unknown)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:419-443](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:419)

```html
}
const sliceStep = sliceReach > 0 ? niceStep(sliceReach / 10) : 1;
const STATUS = ['certified', 'bound-only', 'unknown'];
const STATUS_COLOUR = [[70, 168, 116], [226, 170, 60], [112, 116, 126]];
const INSIDE = [[150, 190, 250], [22, 52, 130]], OUTSIDE = [[250, 224, 184], [140, 58, 22]];
const BOUND_STOPS = [[28, 44, 110], [38, 130, 160], [120, 190, 110], [240, 210, 80], [226, 80, 60]];
const mix = (a, b, t) => [a[0] + (b[0] - a[0]) * t, a[1] + (b[1] - a[1]) * t, a[2] + (b[2] - a[2]) * t];
function boundColour(b) {  // from 1e-16 mm (dark blue) to 1e-3 mm and more (red). Null: there is no bound
  if (!Number.isFinite(b)) return null;
  const t = Math.max(0, Math.min(1, (Math.log10(Math.max(b, 1e-300)) + 16) / 13)) * (BOUND_STOPS.length - 1);
  const k = Math.min(BOUND_STOPS.length - 2, Math.floor(t));
  return mix(BOUND_STOPS[k], BOUND_STOPS[k + 1], t - k);
}
// How many samples of a slice are not certified.
const notCertified = (s) => s.status.reduce((n, st) => n + (st !== 0 ? 1 : 0), 0);
const CHEQUER = (px, py) => (((px >> 2) + (py >> 2)) % 2 ? [96, 98, 106] : [70, 72, 80]);
// The picture of one slice in one layer, as RGBA bytes. Distances and bounds are drawn four
// pixels to a cell and interpolated between the samples; faces and statuses one pixel a sample.
// A distance is drawn only between four certified samples. A value that is not certified is the
// engine's guess, and a guess painted in the colours of an answer would be read as one.
function paintSlice(s, layer) {
  const smooth = layer === 'distance' || layer === 'bound';
  const up = smooth ? 4 : 1;
  const w = (s.nx - 1) * up + 1, h = (s.ny - 1) * up + 1;
  const data = new Uint8Array(w * h * 4);
```
<!-- context:end -->

## Connections
- [[Slices cuts through the field, evaluated by the engine when the page was written; every value is the engine's own number with all its bits, and the page only colours them]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_173