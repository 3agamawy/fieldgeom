---
source_file: "apps/fg/view_page.html"
type: "concept"
community: "Community 173"
location: "L396"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Community_173
---

# Slices: cuts through the field, evaluated by the engine when the page was written; every value is the engine's own number with all its bits, and the page only colours them

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:396-420](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:396)

```html
// ------------------------------------------------------------------------------------- slices
// Cuts through the field, evaluated by the engine when the page was written. Every value here is
// the engine's own number with all its bits. The page only colours them.
const sliceData = JSON.parse($('fg-slices').textContent) ||
                  { note: 'this page was written without slices', list: [], patches: [], diagnostics: [] };
function unpack(text) {
  const s = atob(text), out = new Uint8Array(s.length);
  for (let i = 0; i < s.length; ++i) out[i] = s.charCodeAt(i);
  return out;
}
let sliceReach = 0;  // the largest distance in any slice, mm
for (const s of sliceData.list) {
  s.value = new Float64Array(unpack(s.value).buffer);
  s.bound = new Float32Array(unpack(s.bound).buffer);
  s.patch = new Uint32Array(unpack(s.patch).buffer);
  s.status = unpack(s.status);
  for (const v of s.value) if (Number.isFinite(v) && Math.abs(v) > sliceReach) sliceReach = Math.abs(v);
}
function niceStep(x) {  // 1, 2 or 5 times a power of ten, near x
  const p = Math.pow(10, Math.floor(Math.log10(x))), m = x / p;
  return (m < 1.5 ? 1 : m < 3.5 ? 2 : m < 7.5 ? 5 : 10) * p;
}
const sliceStep = sliceReach > 0 ? niceStep(sliceReach / 10) : 1;
const STATUS = ['certified', 'bound-only', 'unknown'];
const STATUS_COLOUR = [[70, 168, 116], [226, 170, 60], [112, 116, 126]];
```
<!-- context:end -->

## Connections
- [[A slice has four layers distance with contour lines, nearest surface, error bound, and status (certified, bound-only, unknown)]] - `references` [EXTRACTED]
- [[F13 slices in fg view 5 planes per axis by default, 81 samples on the longer side, reaching 15% beyond the model]] - `references` [INFERRED]
- [[P2 criterion 24 every sampled slice value equals the probe at the same point, bit for bit]] - `references` [INFERRED]
- [[The read-out under the pointer point, distance, error bound, status, and the part and face or the graph node that is nearest]] - `references` [EXTRACTED]
- [[plan_slices()]] - `shares_data_with` [INFERRED]

#graphify/concept #graphify/INFERRED #community/Community_173