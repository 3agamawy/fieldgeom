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

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:689-692](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:689)

```html
function kinds(obj) {
  const parts = Object.keys(obj).filter((k) => obj[k] > 0).map((k) => obj[k] + ' ' + k);
  return parts.length ? parts.join(', ') : 'none';
}
```
<!-- context:end -->

## Connections
- [[ViewStats]] - `conceptually_related_to` [INFERRED]
- [[fgview_page.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_124