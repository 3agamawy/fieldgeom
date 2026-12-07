---
source_file: "apps/fg/view_page.html"
type: "concept"
community: "Community 11"
location: "L704"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_11
---

# The page writes its counts and status into data attributes of the body for checks from outside

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:704-728](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:704)

```html
                            ' samples, ' + fmt(s.width / (s.nx - 1)) + ' mm apart', 'dim'));
  const share = (n) => (100 * n / s.status.length).toFixed(1) + '%';
  if (sliceView.layer === 'distance') {
    // The scale runs from the deepest to the outermost certified distance of all slices. Zero is
    // marked where it falls.
    const span = outermost - deepest;
    if (span > 0) {
      const zero = -deepest / span;
      scaleBar(box, (t) => (Math.abs(t - zero) < 0.006 ? [255, 255, 255] : distanceColour(deepest + t * span)),
               [0, 0.25, 0.5, 0.75, 1].map((t) => fmt(Number((deepest + t * span).toPrecision(3)))), 'mm');
    }
    box.appendChild(el('div', 'Blue: inside the material (negative). White: the surface, 0 mm. Brown: outside.'));
    const open = notCertified(s);
    if (open > 0) {
      swatch(box, [96, 98, 106], 'chequered: not certified, so no distance is drawn. ' + open + ' of ' +
                                 s.status.length + ' samples of this slice');
    }
    box.appendChild(el('div', 'A line every ' + fmt(sliceStep) + ' mm. Between samples the picture is interpolated.', 'dim'));
  } else if (sliceView.layer === 'bound') {
    scaleBar(box, (t) => boundColour(Math.pow(10, -15 + 12 * t)), ['1e-15', '1e-12', '1e-9', '1e-6', '1e-3'], 'mm');
    box.appendChild(el('div', 'How far the stated distance can be from the true one. The ends of the scale also stand for less and for more.', 'dim'));
    if (s.bound.some((b) => !Number.isFinite(b))) swatch(box, [96, 98, 106], 'chequered: no bound, the value is not certified');
  } else if (sliceView.layer === 'status') {
    const n = [0, 0, 0];
    for (const st of s.status) n[Math.min(2, st)] += 1;
```
<!-- context:end -->

## Connections
- [[ViewStats]] - `conceptually_related_to` [INFERRED]
- [[fgview_page.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_11