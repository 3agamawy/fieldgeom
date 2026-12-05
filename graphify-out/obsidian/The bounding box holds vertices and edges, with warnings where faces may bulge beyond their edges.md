---
source_file: "apps/fg/view_page.html"
type: "concept"
community: "Bounding Box Reach"
location: "L481"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Bounding_Box_Reach
---

# The bounding box holds vertices and edges, with warnings where faces may bulge beyond their edges

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:481-498](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:481)

```html
  section(side, 'Bounding box (mm)');
  if (s.box_mm) {
    table(side, null, [['min', vec(s.box_mm.min)], ['max', vec(s.box_mm.max)],
                       ['size', s.box_mm.size.map(fmt).join(' × ')]]).className = 'mono';
  } else {
    side.appendChild(el('p', 'None: there is nothing to measure.', 'warn'));
  }
  side.appendChild(el('p', 'Of vertices and edges. Exact along lines, circles and ellipses, within ' +
      fmt(s.box.spline_tolerance_mm) + ' mm along B-spline edges.', 'dim'));
  if (s.box.faces_beyond_edges > 0) {
    side.appendChild(el('p', plural(s.box.faces_beyond_edges, 'face', 'faces') + ' on spheres, tori or surfaces that' +
        ' are not exact can reach beyond their edges: the box may be too small.', 'warn'));
  }
  if (s.box.edges_not_measured > 0) {
    side.appendChild(el('p', plural(s.box.edges_not_measured, 'edge', 'edges') + ' could not be measured: only their ends are in the box.', 'warn'));
  }
  if (!s.box.tight) side.appendChild(el('p', 'So much is placed that the total box may be too large.', 'warn'));
  if (!s.box.complete) side.appendChild(el('p', 'The assembly has more nodes than were visited: the box is partial.', 'bad'));
```
<!-- context:end -->

## Connections
- [[R5 bounding boxes hold vertices and edges; faces that can bulge beyond their edges are counted, not guessed]] - `semantically_similar_to` [INFERRED]
- [[fgview_page.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Bounding_Box_Reach