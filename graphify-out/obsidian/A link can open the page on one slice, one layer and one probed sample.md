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

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:992-1007](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:992)

```html
// What the signed-distance field of the model can answer, as building it found.
function fieldSection(side) {
  section(side, 'Distance field');
  const found = sliceData.diagnostics || [];
  if (sliceData.list.length > 0) {
    side.appendChild(el('p', plural(sliceData.list.length, 'slice', 'slices') + ' through the field, evaluated when this page was written. ' +
        'Pick one above the drawing and move the pointer over it.' + (surface ? ' The part is cut open there. To see the field around it too, untick "shaded surface".' : '')));
  } else {
    side.appendChild(el('p', 'No slices: ' + sliceData.note + '.', 'warn'));
  }
  if (found.length > 0) {
    list(fold(side, (isShape ? 'What building the field found (' : 'What the field cannot answer (') + found.length + ' listed)', found.length <= 12), found);
  } else if (sliceData.list.length > 0) {
    if (!isShape) side.appendChild(el('p', 'Every solid is evaluated exactly.', 'good'));
  }
}
```
<!-- context:end -->

## Connections
- [[A link can open the page on one colouring and one picked edge]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_11