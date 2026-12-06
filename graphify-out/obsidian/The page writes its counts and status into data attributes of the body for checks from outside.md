---
source_file: "apps/fg/view_page.html"
type: "concept"
community: "Community 124"
location: "L689"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_124
---

# The page writes its counts and status into data attributes of the body for checks from outside

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:689-697](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:689)

```html
                            plural(f.lines, 'line', 'lines')].filter(Boolean).join(' · '), 'dim'));
  if (f.originating_system || f.preprocessor) {
    side.appendChild(el('p', 'File exported by ' + [f.originating_system, f.preprocessor].filter(Boolean).join(' / '), 'dim'));
  }
  const status = s.errors > 0 ? ['Read, with ' + plural(s.errors, 'error', 'errors') + ' and ' + plural(s.warnings, 'warning', 'warnings'), 'bad']
               : s.warnings > 0 ? ['Read, with ' + plural(s.warnings, 'warning', 'warnings'), 'warn']
               : ['Read without errors or warnings', 'good'];
  side.appendChild(el('p', status[0], status[1]));
  if (!f.complete) side.appendChild(el('p', 'The file is not complete: its end was not reached in good order.', 'bad'));
```
<!-- context:end -->

## Connections
- [[ViewStats]] - `conceptually_related_to` [INFERRED]
- [[fgview_page.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_124