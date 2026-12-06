---
source_file: "docs/interactives/w02-plate-2d.html"
type: "concept"
community: "Explainer Pages"
location: "L57"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Explainer_Pages
---

# The B-rep side changes topology as the hole moves: a second loop inside, or split edge, trimmed arc and six vertices when it crosses the edge

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[interactivesw02-plate-2d.html|docs/interactives/w02-plate-2d.html]] · [docs/interactives/w02-plate-2d.html:57-62](vscode://file/C:/Users/3agamawy/fieldgeom/docs/interactives/w02-plate-2d.html:57)

```html
 if(cx+r<X1){
  face=box+` M${cx+r} ${CY}A${r} ${r} 0 1 0 ${cx-r} ${CY}A${r} ${r} 0 1 0 ${cx+r} ${CY}Z`;
  e=line(X0,Y0,X1,Y0)+line(X1,Y0,X1,Y1)+line(X1,Y1,X0,Y1)+line(X0,Y1,X0,Y0)+`<circle cx="${cx}" cy="${CY}" r="${r}" stroke="#D85A30"/>`;
  topo='4 lines + 1 circle · 4 vertices · 1 face with 2 loops';
  txt='Hole inside: the face gets a second loop (an inner boundary).';
 }else if(cx-r>=X1){
```
<!-- context:end -->

## Connections
- [[B-rep in 3D 6 faces and 12 edges, 7 and 14 with the hole inside, 8 and 18 when it breaks through]] - `semantically_similar_to` [INFERRED]
- [[B-rep kernel column (Open CASCADE, Parasolid) editable B-rep, topology and NURBS, case-by-case surface intersection, Booleans rebuild topology, mostly serial CPU with healing, tessellate then render]] - `semantically_similar_to` [INFERRED]
- [[interactivesw02-plate-2d.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/INFERRED #community/Explainer_Pages