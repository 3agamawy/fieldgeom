---
source_file: "docs/interactives/w05-plate-3d.html"
type: "concept"
community: "Explainer Pages"
location: "L42"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Explainer_Pages
---

# Field in 3D: see-through shells at d = 0.12, 0.24 and 0.36, ray-marched in WebGL

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[interactivesw05-plate-3d.html|docs/interactives/w05-plate-3d.html]] · [docs/interactives/w05-plate-3d.html:42-45](vscode://file/C:/Users/3agamawy/fieldgeom/docs/interactives/w05-plate-3d.html:42)

```html
void shell(inout vec4 acc,vec3 p,vec3 rd,float dp,float d,float lv,float k){
 if((dp-lv)*(d-lv)<0.){vec3 n=nrm(p);float fr=pow(1.-abs(dot(n,rd)),2.);
  vec3 c=uDark>.5?mix(vec3(.36,.79,.65),vec3(.62,.88,.78),k):mix(vec3(.06,.55,.4),vec3(.45,.8,.68),k);
  add(acc,c*(.75+.25*max(dot(n,L),0.)),.07+.32*fr);}}
```
<!-- context:end -->

## Connections
- [[The field side is one function, f(p) = max(box(p), -hole(p)); moving the hole changes one number]] - `semantically_similar_to` [INFERRED]
- [[imgplate-3d.png]] - `references` [EXTRACTED]
- [[interactivesw05-plate-3d.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Explainer_Pages