---
source_file: "apps/fg/view_page.html"
type: "concept"
community: "Community 10"
location: "L672"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_10
---

# A link can open the page on one colouring and one picked edge

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:672-688](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:672)

```html
  const part = model.parts[inst.part];
  const edge = part.edges[hit.edge];
  box.className = '';
  box.appendChild(el('div', 'Edge ' + hit.edge + ' of part ' + (inst.part + 1) +
                            (part.name ? ' "' + part.name + '"' : '')));
  const t = el('table');
  const row = (k, v, cls) => { const tr = el('tr'); tr.appendChild(el('th', k)); tr.appendChild(el('td', v, cls)); t.appendChild(tr); };
  row('STEP entity', '#' + edge.id + ' EDGE_CURVE');
  row('Curve', edge.curve + (edge.curve_id ? '  #' + edge.curve_id + ' ' + edge.curve_type : ''));
  if (!edge.drawn) row('Drawn', 'no: its curve cannot be drawn. The dashed red line joins its two ends.', 'bad');
  row('Faces', edge.faces.length === 0 ? 'none' :
      edge.faces.map((f) => 'face ' + f + ' (#' + part.faces[f][0] + ' ' + part.faces[f][1] + ')').join(',  '));
  row('Instance', (hit.inst + 1) + ' of ' + model.instances.length + ':  ' + (inst.path || '(unnamed)'));
  box.appendChild(t);
  document.body.dataset.fgPicked = String(edge.id);
  draw();
}
```
<!-- context:end -->

## Connections
- [[A link can open the page on one slice, one layer and one probed sample]] - `references` [EXTRACTED]
- [[Click an edge the nearest piece within 7 pixels; shows its STEP entity, curve, faces and placed part]] - `conceptually_related_to` [EXTRACTED]
- [[fgview_page.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_10