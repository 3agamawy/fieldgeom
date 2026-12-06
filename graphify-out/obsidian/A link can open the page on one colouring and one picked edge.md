---
source_file: "apps/fg/view_page.html"
type: "concept"
community: "Community 124"
location: "L672"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_124
---

# A link can open the page on one colouring and one picked edge

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:672-696](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:672)

```html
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
function buildReport() {
  const side = $('side'), f = report.file, s = report.summary;
  side.appendChild(el('h1', f.name));
  side.appendChild(el('p', [f.format, f.application_protocol, plural(report.accounting.instances, 'instance', 'instances'),
                            plural(f.lines, 'line', 'lines')].filter(Boolean).join(' · '), 'dim'));
  if (f.originating_system || f.preprocessor) {
    side.appendChild(el('p', 'File exported by ' + [f.originating_system, f.preprocessor].filter(Boolean).join(' / '), 'dim'));
  }
  const status = s.errors > 0 ? ['Read, with ' + plural(s.errors, 'error', 'errors') + ' and ' + plural(s.warnings, 'warning', 'warnings'), 'bad']
               : s.warnings > 0 ? ['Read, with ' + plural(s.warnings, 'warning', 'warnings'), 'warn']
               : ['Read without errors or warnings', 'good'];
  side.appendChild(el('p', status[0], status[1]));
```
<!-- context:end -->

## Connections
- [[Click an edge the nearest piece within 7 pixels; shows its STEP entity, curve, faces and placed part]] - `conceptually_related_to` [EXTRACTED]
- [[fgview_page.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_124