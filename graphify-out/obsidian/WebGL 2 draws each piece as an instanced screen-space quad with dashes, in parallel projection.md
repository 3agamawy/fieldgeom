---
source_file: "apps/fg/view_page.html"
type: "concept"
community: "Community 124"
location: "L250"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_124
---

# WebGL 2 draws each piece as an instanced screen-space quad with dashes, in parallel projection

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:250-270](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:250)

```html
}
function turn(dx, dy) {  // about the screen's vertical and horizontal axes
  const r = cam.rot, cy = Math.cos(dx), sy = Math.sin(dx), cx = Math.cos(dy), sx = Math.sin(dy);
  const out = new Array(9);
  for (let c = 0; c < 3; ++c) {
    const x = r[c], y = r[3 + c], z = r[6 + c];
    const x1 = cy * x + sy * z, z1 = -sy * x + cy * z;
    out[c] = x1; out[3 + c] = cx * y - sx * z1; out[6 + c] = sx * y + cx * z1;
  }
  // Keep the three rows at right angles and of length one.
  const a = norm3(out.slice(0, 3));
  const cz = norm3(cross(a, out.slice(3, 6)));
  const b2 = cross(cz, a);
  cam.rot = [...a, ...b2, ...cz];
}
function toScreen(p, w, h) {  // CSS pixels, and depth towards the viewer
  const r = cam.rot, t = cam.target;
  const x = p[0] - t[0], y = p[1] - t[1], z = p[2] - t[2];
  return [w / 2 + cam.scale * (r[0] * x + r[1] * y + r[2] * z),
          h / 2 - cam.scale * (r[3] * x + r[4] * y + r[5] * z), r[6] * x + r[7] * y + r[8] * z];
}
```
<!-- context:end -->

## Connections
- [[fgview_page.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_124