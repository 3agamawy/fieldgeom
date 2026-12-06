---
source_file: "apps/fg/view_page.html"
type: "concept"
community: "Community 125"
location: "L218"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Community_125
---

# A shape file has no edges to draw: the slices then give the size of the view

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:218-230](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:218)

```html
  if (lo[0] > hi[0]) {  // nothing is drawn (a shape file has no edges): the slices give the size
    for (const s of sliceData.list) {
      for (const a of [-0.5, 0.5]) {
        for (const b of [-0.5, 0.5]) {
          for (let c = 0; c < 3; ++c) {
            const v = s.origin[c] + a * s.width * s.u[c] + b * s.height * s.v[c];
            if (v < lo[c]) lo[c] = v;
            if (v > hi[c]) hi[c] = v;
          }
        }
      }
    }
  }
```
<!-- context:end -->

## Connections
- [[H10 fg view shows a shape file as slices only]] - `references` [INFERRED]

#graphify/concept #graphify/INFERRED #community/Community_125