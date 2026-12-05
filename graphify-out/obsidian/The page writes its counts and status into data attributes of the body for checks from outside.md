---
source_file: "apps/fg/view_page.html"
type: "concept"
community: "View Page and Decisions"
location: "L689"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/View_Page_and_Decisions
---

# The page writes its counts and status into data attributes of the body for checks from outside

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:688-696](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:688)

```html
// For checks from outside: what the page holds once it stands.
document.body.dataset.fgEdges = String(model.parts.reduce((n, p) => n + p.edges.length, 0));
document.body.dataset.fgSegments = String(layers.edges.count);
document.body.dataset.fgChords = String(layers.chords.count);
document.body.dataset.fgInstances = String(model.instances.length);
if (document.body.dataset.fgStatus !== 'error') document.body.dataset.fgStatus = 'ok';
</script>
</body>
</html>
```
<!-- context:end -->

## Connections
- [[ViewStats]] - `conceptually_related_to` [INFERRED]
- [[fgview_page.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/View_Page_and_Decisions