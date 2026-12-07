---
source_file: "apps/fg/view_page.html"
type: "concept"
community: "Community 129"
location: "L218"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Community_129
---

# A shape file has no edges to draw: the slices then give the size of the view

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:218-227](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:218)

```html
  for (let t = 0; t < surface.index.length; t += 3) {
    for (let k = 0; k < 3; ++k) {
      const a = surface.index[t + k], b = surface.index[t + (k + 1) % 3], pa = place[a], pb = place[b];
      if (pa === pb) continue;
      const back = pb * place.length + pa, other = open.get(back);  // the other way round
      if (other === undefined) { open.set(pa * place.length + pb, a); continue; }
      const c = (n[4 * a] * n[4 * other] + n[4 * a + 1] * n[4 * other + 1] + n[4 * a + 2] * n[4 * other + 2]) / 16129;
      if (surface.patch[a] !== surface.patch[other] && c < 0.9) lines.push(a, b);
    }
  }
```
<!-- context:end -->

## Connections
- [[H10 fg view shows a shape file as slices only]] - `references` [INFERRED]

#graphify/concept #graphify/INFERRED #community/Community_129