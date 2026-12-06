---
source_file: "apps/fg/view_page.html"
type: "concept"
community: "Census State"
location: "L689"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Census_State
---

# The page writes its counts and status into data attributes of the body for checks from outside

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:690-714](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:690)

```html
// ------------------------------------------------------------------------------------- report
function section(parent, title) { parent.appendChild(el('h2', title)); }
// `numeric` lists the columns of numbers, `long` those whose text may be broken anywhere (type names).
function table(parent, head, rows, numeric, long) {
  const t = el('table');
  if (head) { const tr = el('tr'); head.forEach((h) => tr.appendChild(el('th', h))); t.appendChild(tr); }
  rows.forEach((r) => {
    const tr = el('tr');
    r.forEach((c, i) => tr.appendChild(el('td', c, numeric && numeric.includes(i) ? 'n' : long && long.includes(i) ? 'long' : '')));
    t.appendChild(tr);
  });
  parent.appendChild(t);
  return t;
}
function kinds(obj) {
  const parts = Object.keys(obj).filter((k) => obj[k] > 0).map((k) => obj[k] + ' ' + k);
  return parts.length ? parts.join(', ') : 'none';
}
function fold(parent, title, open) {
  const d = el('details');
  d.open = !!open;
  d.appendChild(el('summary', title));
  parent.appendChild(d);
  return d;
}
```
<!-- context:end -->

## Connections
- [[ViewStats]] - `conceptually_related_to` [INFERRED]
- [[fgview_page.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Census_State