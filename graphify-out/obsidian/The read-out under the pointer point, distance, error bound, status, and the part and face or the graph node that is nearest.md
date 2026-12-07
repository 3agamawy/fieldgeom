---
source_file: "apps/fg/view_page.html"
type: "concept"
community: "Community 162"
location: "L597"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_162
---

# The read-out under the pointer: point, distance, error bound, status, and the part and face or the graph node that is nearest

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:597-621](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:597)

```html
  s.status = unpack(s.status);
  s.value.forEach((v, k) => {
    if (s.status[k] !== 0) return;
    deepest = Math.min(deepest, v);
    outermost = Math.max(outermost, v);
    sliceReach = Math.max(outermost, -deepest);
  });
}
function niceStep(x) {  // 1, 2 or 5 times a power of ten, near x
  const p = Math.pow(10, Math.floor(Math.log10(x))), m = x / p;
  return (m < 1.5 ? 1 : m < 3.5 ? 2 : m < 7.5 ? 5 : 10) * p;
}
const sliceStep = sliceReach > 0 ? niceStep(sliceReach / 10) : 1;
const STATUS = ['certified', 'bound-only', 'unknown'];
const STATUS_COLOUR = [[70, 168, 116], [226, 170, 60], [112, 116, 126]];
const INSIDE = [[150, 190, 250], [22, 52, 130]], OUTSIDE = [[250, 224, 184], [140, 58, 22]];
const BOUND_STOPS = [[28, 44, 110], [38, 130, 160], [120, 190, 110], [240, 210, 80], [226, 80, 60]];
const mix = (a, b, t) => [a[0] + (b[0] - a[0]) * t, a[1] + (b[1] - a[1]) * t, a[2] + (b[2] - a[2]) * t];
function distanceColour(d) {
  const t = Math.sqrt(Math.min(1, Math.abs(d) / sliceReach));
  return d < 0 ? mix(INSIDE[0], INSIDE[1], t) : mix(OUTSIDE[0], OUTSIDE[1], t);
}
function boundColour(b) {  // from 1e-15 mm (dark blue) to 1e-3 mm and more (red). Null: there is no bound
  if (!Number.isFinite(b)) return null;
  const t = Math.max(0, Math.min(1, (Math.log10(Math.max(b, 1e-300)) + 15) / 12)) * (BOUND_STOPS.length - 1);
```
<!-- context:end -->

## Connections
- [[F12 what fg probe prints value, side, error bound, status, gradient, the name of the surface, the closest point]] - `references` [INFERRED]
- [[Slices cuts through the field, evaluated by the engine when the page was written; every value is the engine's own number with all its bits, and the page only colours them]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_162