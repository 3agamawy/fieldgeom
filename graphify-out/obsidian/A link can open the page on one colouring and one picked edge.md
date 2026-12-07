---
source_file: "apps/fg/view_page.html"
type: "concept"
community: "Community 11"
location: "L687"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_11
---

# A link can open the page on one colouring and one picked edge

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:687-711](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:687)

```html
out vec4 colour;
void main() { colour = vec4(texture(tex, uv).rgb, 0.94); }`;
const slicesOf = (axis) => sliceData.list.filter((s) => s.axis === axis);
function swatch(box, rgb, text) {
  const d = el('div'), s = el('span', null, 'sw');
  s.style.background = 'rgb(' + rgb.map(Math.round).join(',') + ')';
  d.appendChild(s);
  d.appendChild(el('span', text));
  box.appendChild(d);
}
function buildSliceLegend() {
  const box = $('slice-legend'), s = sliceView.shown;
  box.textContent = '';
  if (!sliceData.list.length) { box.appendChild(el('div', 'No slices: ' + sliceData.note + '.', 'warn')); return; }
  if (!s) return;
  box.appendChild(el('div', LAYER[sliceView.layer]));
  box.appendChild(el('div', 'Slice ' + s.axis + ' = ' + fmt(s.at) + ' mm: ' + s.nx + ' x ' + s.ny +
                            ' samples, ' + fmt(s.width / (s.nx - 1)) + ' mm apart', 'dim'));
  const share = (n) => (100 * n / s.status.length).toFixed(1) + '%';
  if (sliceView.layer === 'distance') {
    // The scale runs from the deepest to the outermost certified distance of all slices. Zero is
    // marked where it falls.
    const span = outermost - deepest;
    if (span > 0) {
      const zero = -deepest / span;
```
<!-- context:end -->

## Connections
- [[A link can open the page on one slice, one layer and one probed sample]] - `references` [EXTRACTED]
- [[Click an edge the nearest piece within 7 pixels; shows its STEP entity, curve, faces and placed part]] - `conceptually_related_to` [EXTRACTED]
- [[fgview_page.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_11