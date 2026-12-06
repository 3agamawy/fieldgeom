---
source_file: "apps/fg/view_page.html"
type: "concept"
community: "Fixture Part Writers"
location: "L490"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Fixture_Part_Writers
---

# The bounding box holds vertices and edges, with warnings where faces may bulge beyond their edges

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:490-514](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:490)

```html
}`;
const SLICE_FS = `#version 300 es
precision mediump float;
uniform sampler2D tex;
in vec2 uv;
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
  box.appendChild(el('div', 'Slice ' + s.axis + ' = ' + fmt(s.at) + ' mm: ' + s.nx + ' x ' + s.ny +
                            ' samples, ' + fmt(s.width / (s.nx - 1)) + ' mm apart', 'dim'));
  if (sliceView.layer === 'distance') {
    swatch(box, INSIDE[1], 'inside (negative), darker with depth');
    swatch(box, OUTSIDE[1], 'outside, darker with distance');
```
<!-- context:end -->

## Connections
- [[R5 bounding boxes hold vertices and edges; faces that can bulge beyond their edges are counted, not guessed]] - `semantically_similar_to` [INFERRED]
- [[fgview_page.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Fixture_Part_Writers