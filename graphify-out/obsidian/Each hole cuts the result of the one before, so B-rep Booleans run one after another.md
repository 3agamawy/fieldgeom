---
source_file: "docs/interactives/w07-brep-pipeline.html"
type: "rationale"
community: "Explainer Pages"
location: "L67"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Explainer_Pages
---

# Each hole cuts the result of the one before, so B-rep Booleans run one after another

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[interactivesw07-brep-pipeline.html|docs/interactives/w07-brep-pipeline.html]] · [docs/interactives/w07-brep-pipeline.html:67](vscode://file/C:/Users/3agamawy/fieldgeom/docs/interactives/w07-brep-pipeline.html:67)

```html
 if(cur>=0){const h=M.holes[cur];msg=`<b>Hole ${cur+1} of ${N}</b> · intersect cylinder with ${h.k} candidate faces → split faces → sew → validate. Hole ${cur+2<=N?cur+2:'—'} can't start until this one is finished: it cuts the result of this one.`;}
```
<!-- context:end -->

## Connections
- [[Moving a B-rep kernel onto the GPU does not shorten the chain of Booleans and adds copies]] - `rationale_for` [EXTRACTED]
- [[interactivesw07-brep-pipeline.html]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Explainer_Pages