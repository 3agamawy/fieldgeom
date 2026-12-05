---
source_file: "apps/fg/view_page.html"
type: "concept"
community: "View Page and Decisions"
location: "L672"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/View_Page_and_Decisions
---

# A link can open the page on one colouring and one picked edge

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:672-686](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:672)

```html
// A link can open the page on one edge and one colouring:  page.html#colour=instance&pick=1.7
// (pick = placed part, counted from 1, then the edge's index in its part).
new URLSearchParams(location.hash.slice(1)).forEach((value, key) => {
  if (key === 'colour') {
    const input = document.querySelector('input[name=mode][value="' + value.replace(/[^a-z]/g, '') + '"]');
    if (input) { input.checked = true; recolour(); }
  } else if (key === 'pick') {
    const [inst, edge] = value.split('.').map((v) => parseInt(v, 10));
    const placed = model.instances[inst - 1];
    if (placed && model.parts[placed.part].edges[edge]) {
      const name = model.parts[placed.part].edges[edge].drawn ? 'edges' : 'chords';
      select({ name, inst: inst - 1, edge });
    }
  }
});
```
<!-- context:end -->

## Connections
- [[Click an edge the nearest piece within 7 pixels; shows its STEP entity, curve, faces and placed part]] - `conceptually_related_to` [EXTRACTED]
- [[fgview_page.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/View_Page_and_Decisions