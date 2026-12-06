---
source_file: "apps/fg/view_page.html"
type: "concept"
community: "Community 159"
location: "L597"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_159
---

# The read-out under the pointer: point, distance, error bound, status, and the part and face or the graph node that is nearest

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:596-623](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:596)

```html
// What the engine found at one sample: its own numbers, not the interpolated picture.
function showProbe(hit) {
  const box = $('slice-probe');
  box.textContent = '';
  delete document.body.dataset.fgProbe;
  if (!hit) {
    if (sliceView.shown) box.appendChild(el('div', 'Move the pointer over the slice to read a sample.', 'dim'));
    return;
  }
  const s = hit.s, k = hit.j * s.nx + hit.i;
  const x = -0.5 * s.width + hit.i * (s.width / (s.nx - 1)), y = -0.5 * s.height + hit.j * (s.height / (s.ny - 1));
  const p = [0, 1, 2].map((c) => s.origin[c] + x * s.u[c] + y * s.v[c]);
  const v = s.value[k], b = s.bound[k], st = Math.min(2, s.status[k]), patch = sliceData.patches[s.patch[k]];
  const t = el('table');
  const row = (name, text, cls) => { const tr = el('tr'); tr.appendChild(el('th', name)); tr.appendChild(el('td', text, cls)); t.appendChild(tr); };
  row('Point', vec(p) + ' mm');
  row(st === 0 ? 'Distance' : 'Distance (a guess)', String(v) + ' mm' + (v > b ? ', outside' : v < -b ? ', inside' : Number.isFinite(b) ? ', on the surface within the bound' : ', side not known'), 'mono');
  row('Error bound', Number.isFinite(b) ? b.toExponential(2) + ' mm' : 'none');
  row('Status', STATUS[st], st === 0 ? 'good' : st === 1 ? 'warn' : 'dim');
  if (patch && patch.kind) {  // a primitive of the graph, not an imported solid
    row('Nearest surface', patch.kind + (patch.name ? ' "' + patch.name + '"' : '') + ' (node ' + patch.node + ', face ' + patch.face + ')');
  } else if (patch) {
    row('Part', (patch.part || '(unnamed)') + (patch.path ? ',  placed by ' + patch.path : ''));
    if (patch.id !== undefined) row('Nearest face', 'face ' + patch.face + ' (#' + patch.id + ' ' + patch.type + ', ' + patch.surface + ')');
  }
  box.appendChild(t);
  document.body.dataset.fgProbe = String(v);
}
```
<!-- context:end -->

## Connections
- [[F12 what fg probe prints value, side, error bound, status, gradient, the name of the surface, the closest point]] - `references` [INFERRED]
- [[Slices cuts through the field, evaluated by the engine when the page was written; every value is the engine's own number with all its bits, and the page only colours them]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_159