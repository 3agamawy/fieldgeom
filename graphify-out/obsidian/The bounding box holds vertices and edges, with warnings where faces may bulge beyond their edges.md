---
source_file: "apps/fg/view_page.html"
type: "concept"
community: "Community 168"
location: "L481"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_168
---

# The bounding box holds vertices and edges, with warnings where faces may bulge beyond their edges

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:481-505](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:481)

```html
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
    swatch(box, [255, 255, 255], 'the surface (distance 0)');
    box.appendChild(el('div', 'A line every ' + fmt(sliceStep) + ' mm. Between samples the picture is interpolated.', 'dim'));
  } else if (sliceView.layer === 'bound') {
    [1e-16, 1e-13, 1e-10, 1e-6, 1e-3].forEach((b, k) => swatch(box, boundColour(b), b.toExponential(0) + ' mm' + (k === 4 ? ' and more' : '')));
    swatch(box, [96, 98, 106], 'chequered: no bound, the value is not certified');
  } else if (sliceView.layer === 'status') {
    const n = [0, 0, 0];
    for (const st of s.status) n[Math.min(2, st)] += 1;
    STATUS.forEach((name, k) => swatch(box, STATUS_COLOUR[k], name + ':  ' + n[k]));
  } else {
    box.appendChild(el('div', 'One colour per nearest face and placement: ' + new Set(s.patch).size + ' in this slice.', 'dim'));
  }
}
```
<!-- context:end -->

## Connections
- [[R5 bounding boxes hold vertices and edges; faces that can bulge beyond their edges are counted, not guessed]] - `semantically_similar_to` [INFERRED]
- [[fgview_page.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_168