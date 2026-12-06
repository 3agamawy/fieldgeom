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

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:250-257](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:250)

```html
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