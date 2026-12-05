---
source_file: "apps/fg/view_page.html"
type: "concept"
community: "Face-Set Leaf and Numerics"
location: "L500"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Face-Set_Leaf_and_Numerics
---

# Tolerance per part: stated by the file against measured (the largest gap between pieces the file joins)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:500-505](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:500)

```html
  section(side, 'Tolerance (mm)');
  table(side, ['Part', 'Stated by the file', 'Measured'], report.parts.map((p, i) => [
    i + 1, p.stated_tolerance_mm === null ? 'not stated' : fmt(p.stated_tolerance_mm), fmt(p.measured_tolerance_mm)]));
  side.appendChild(el('p', 'Measured: the largest gap between pieces the file joins (a vertex and its edge curves, an edge' +
      ' curve and its surfaces). ' + plural(s.edge_uses_not_measured_for_tolerance, 'use', 'uses') +
      ' of an edge could not be measured.', 'dim'));
```
<!-- context:end -->

## Connections
- [[N11 the tolerance of a file is measured at import and 2 x tau is part of every error bound]] - `references` [INFERRED]
- [[The tolerance of the file is measured on import and 2 x tau is part of every error bound]] - `references` [INFERRED]
- [[fgview_page.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/INFERRED #community/Face-Set_Leaf_and_Numerics