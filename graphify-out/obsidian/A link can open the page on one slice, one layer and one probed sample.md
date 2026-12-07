---
source_file: "apps/fg/view_page.html"
type: "concept"
community: "Community 11"
location: "L993"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_11
---

# A link can open the page on one slice, one layer and one probed sample

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:993-1017](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:993)

```html
  let best = null, bestZ = -Infinity;
  const p = [0, 0, 0].map(() => [0, 0, 0]);
  for (let t = 0; t < surface.index.length; t += 3) {
    for (let k = 0; k < 3; ++k) {
      const i = 3 * surface.index[t + k];
      p[k] = toScreen([at[i], at[i + 1], at[i + 2]], w, h);
    }
    const side = (a, b) => (b[0] - a[0]) * (py - a[1]) - (b[1] - a[1]) * (px - a[0]);
    const u = side(p[1], p[2]), v = side(p[2], p[0]), s = side(p[0], p[1]), sum = u + v + s;
    if (sum === 0 || u / sum < 0 || v / sum < 0 || s / sum < 0) continue;
    const z = (u * p[0][2] + v * p[1][2] + s * p[2][2]) / sum;
    if (z <= bestZ) continue;
    const point = [0, 1, 2].map((c) => (u * at[3 * surface.index[t] + c] + v * at[3 * surface.index[t + 1] + c] +
                                        s * at[3 * surface.index[t + 2] + c]) / sum);
    if (point[0] * cut[0] + point[1] * cut[1] + point[2] * cut[2] > cut[3]) continue;
    bestZ = z;
    best = { patch: surface.patch[surface.index[t]], point };
  }
  return best;
}
const mode = () => document.querySelector('input[name=mode]:checked').value;
function select(hit) {
  const box = $('pick');
  box.textContent = '';
  if (picked && picked.vao) { gl.deleteVertexArray(picked.vao); }
```
<!-- context:end -->

## Connections
- [[A link can open the page on one colouring and one picked edge]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_11