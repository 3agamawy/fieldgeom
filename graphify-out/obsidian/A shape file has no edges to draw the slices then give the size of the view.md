---
source_file: "apps/fg/view_page.html"
type: "concept"
community: "Community 115"
location: "L218"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Community_115
---

# A shape file has no edges to draw: the slices then give the size of the view

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:218-242](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:218)

```html
      let prev = place(inst.matrix, p[0], p[1], p[2]);
      let along = 0;
      for (let i = 3; i + 2 < p.length; i += 3) {
        const next = place(inst.matrix, p[i], p[i + 1], p[i + 2]);
        const len = Math.hypot(next[0] - prev[0], next[1] - prev[1], next[2] - prev[2]);
        layer.geo.set([prev[0], prev[1], prev[2], next[0], next[1], next[2], along, along + len],
                      k * 8);
        layer.ref[k * 2] = ii;
        layer.ref[k * 2 + 1] = ei;
        along += len;
        prev = next;
        ++k;
      }
    });
  });
  return layer;
}
const layers = { edges: buildLayer(true), chords: buildLayer(false) };
// The creases of the drawn surface, for a shape that has no edges of its own: the sides where two
// faces meet at an angle.
function buildCreases() {
  const at = new Map(), place = new Uint32Array(surface.patch.length);  // corners that stand in one place
  for (let i = 0; i < place.length; ++i) {
    const key = surface.point[3 * i] + ',' + surface.point[3 * i + 1] + ',' + surface.point[3 * i + 2];
    if (!at.has(key)) at.set(key, i);
```
<!-- context:end -->

## Connections
- [[H10 fg view shows a shape file as slices only]] - `references` [INFERRED]

#graphify/concept #graphify/INFERRED #community/Community_115