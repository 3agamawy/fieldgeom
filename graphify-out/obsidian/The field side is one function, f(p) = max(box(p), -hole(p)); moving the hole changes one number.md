---
source_file: "docs/interactives/w02-plate-2d.html"
type: "concept"
community: "Explainer Pages"
location: "L50"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Explainer_Pages
---

# The field side is one function, f(p) = max(box(p), -hole(p)); moving the hole changes one number

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[interactivesw02-plate-2d.html|docs/interactives/w02-plate-2d.html]] · [docs/interactives/w02-plate-2d.html:50](vscode://file/C:/Users/3agamawy/fieldgeom/docs/interactives/w02-plate-2d.html:50)

```html
function sd(x,y,cx,r){const b=sdBox(x,y),h=r-Math.hypot(x-cx,y-CY);return {d:Math.max(b,h),win:b>=h?'box':'hole'};}
```
<!-- context:end -->

## Connections
- [[Field in 3D see-through shells at d = 0.12, 0.24 and 0.36, ray-marched in WebGL]] - `semantically_similar_to` [INFERRED]
- [[Sign convention negative inside (union = min)]] - `references` [INFERRED]
- [[The field graph is the design model parametric, editable, serializable, diffable]] - `conceptually_related_to` [INFERRED]
- [[imgplate-2d.png]] - `references` [EXTRACTED]
- [[interactivesw02-plate-2d.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/INFERRED #community/Explainer_Pages