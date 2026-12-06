---
source_file: "docs/interactives/w05-plate-3d.html"
type: "concept"
community: "Explainer Pages"
location: "L102"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Explainer_Pages
---

# B-rep in 3D: 6 faces and 12 edges, 7 and 14 with the hole inside, 8 and 18 when it breaks through

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[interactivesw05-plate-3d.html|docs/interactives/w05-plate-3d.html]] · [docs/interactives/w05-plate-3d.html:102-107](vscode://file/C:/Users/3agamawy/fieldgeom/docs/interactives/w05-plate-3d.html:102)

```html
function readB(){const X1=1.6;let topo,txt;
 if(S.cx+S.r<X1){topo='7 faces · 14 edges';txt='Hole inside: top and bottom faces each gain an inner loop (a circle edge).';}
 else if(S.cx-S.r>=X1){topo='6 faces · 12 edges';txt='Hole misses the plate: plain box.';}
 else{topo='8 faces · 18 edges';txt='Hole breaks through: the right face splits in two, circles become arcs, 2 new vertical edges.';}
 const el=document.getElementById('bread');el.innerHTML=`<b>${topo}</b><br>${txt}`;
 if(lastTopo&&lastTopo!==topo){el.classList.remove('flash');void el.offsetWidth;el.classList.add('flash');}lastTopo=topo;}
```
<!-- context:end -->

## Connections
- [[The B-rep side changes topology as the hole moves a second loop inside, or split edge, trimmed arc and six vertices when it crosses the edge]] - `semantically_similar_to` [INFERRED]
- [[interactivesw05-plate-3d.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Explainer_Pages