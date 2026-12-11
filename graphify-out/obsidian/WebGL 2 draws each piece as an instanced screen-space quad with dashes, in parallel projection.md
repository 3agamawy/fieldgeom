---
source_file: "apps/fg/view_page.html"
type: "concept"
community: "Community 280"
location: "L250"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_280
---

# WebGL 2 draws each piece as an instanced screen-space quad with dashes, in parallel projection

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:250-270](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:250)

```html
  const open = new Map(), lines = [], n = surface.normal;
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
  const layer = { count: lines.length / 2, geo: new Float32Array(lines.length * 4), col: new Uint8Array(lines.length * 4),
                  ref: new Uint32Array(lines.length), visible: true };
  for (let k = 0; k < layer.count; ++k) {
    layer.geo.set(surface.point.subarray(3 * lines[2 * k], 3 * lines[2 * k] + 3), 8 * k);
    layer.geo.set(surface.point.subarray(3 * lines[2 * k + 1], 3 * lines[2 * k + 1] + 3), 8 * k + 3);
    layer.col.set([24, 28, 34, 255, 24, 28, 34, 255], 8 * k);
  }
  return layer;
}
const creases = surface && !layers.edges.count ? buildCreases() : null;
```
<!-- context:end -->

## Connections
- [[fgview_page.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_280