---
source_file: "apps/fg/view_page.html"
type: "concept"
community: "Community 6"
location: "L500"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Community_6
---

# Tolerance per part: stated by the file against measured (the largest gap between pieces the file joins)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:500-524](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:500)

```html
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
    swatch(box, [255, 255, 255], 'the surface (distance 0)');
    const open = notCertified(s);
    if (open > 0) {
      swatch(box, [96, 98, 106], 'chequered: not certified, so no distance is drawn. ' + open + ' of ' +
                                 s.status.length + ' samples of this slice');
    }
    box.appendChild(el('div', 'A line every ' + fmt(sliceStep) + ' mm. Between samples the picture is interpolated.', 'dim'));
  } else if (sliceView.layer === 'bound') {
    [1e-16, 1e-13, 1e-10, 1e-6, 1e-3].forEach((b, k) => swatch(box, boundColour(b), b.toExponential(0) + ' mm' + (k === 4 ? ' and more' : '')));
    swatch(box, [96, 98, 106], 'chequered: no bound, the value is not certified');
```
<!-- context:end -->

## Connections
- [[N11 the tolerance of a file is measured at import and 2 x tau is part of every error bound]] - `references` [INFERRED]
- [[The tolerance of the file is measured on import and 2 x tau is part of every error bound]] - `references` [INFERRED]
- [[fgview_page.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/INFERRED #community/Community_6