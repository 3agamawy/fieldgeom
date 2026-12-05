---
source_file: "apps/fg/view_page.html"
type: "concept"
community: "No Silent Skips"
location: "L529"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/No_Silent_Skips
---

# Not converted: deferred, unsupported and unknown entity types, each with its count

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:529-540](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:529)

```html
  section(side, 'Not converted');
  const left = report.census.filter((c) => c.treatment === 'deferred' || c.treatment === 'unsupported' ||
                                           c.treatment === 'unknown' || c.reported > 0);
  if (left.length === 0) {
    side.appendChild(el('p', 'Every type in the file is read or ignored by design.', 'good'));
  } else {
    table(side, ['Entity type', 'Count', 'Treatment', 'Reported'],
          left.map((c) => [c.type.split('+').join(' + '), c.count,
                           c.treatment + (c.kind && c.treatment !== 'read' ? ': ' + c.kind : ''), c.reported]), [1, 3], [0]);
    side.appendChild(el('p', '"deferred": recognized, read in a later step (freeform geometry). "unsupported": recognized,' +
        ' not read. "unknown": a type this reader does not know.', 'dim'));
  }
```
<!-- context:end -->

## Connections
- [[Entity groups and their treatment read, recognized for P5, unsupported, ignored by design]] - `references` [INFERRED]
- [[Never fail silently unsupported or malformed STEP entities are reported in the API and UI]] - `references` [INFERRED]
- [[S8 an importer cannot skip an entity silently used + ignored + reported must add up]] - `references` [INFERRED]
- [[fgview_page.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/INFERRED #community/No_Silent_Skips