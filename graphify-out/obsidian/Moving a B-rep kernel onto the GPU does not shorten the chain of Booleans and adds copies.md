---
source_file: "docs/interactives/w07-brep-pipeline.html"
type: "rationale"
community: "Explainer Pages"
location: "L43"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Explainer_Pages
---

# Moving a B-rep kernel onto the GPU does not shorten the chain of Booleans and adds copies

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** The chain is serial, so more parallel hardware does not help it

From [[interactivesw07-brep-pipeline.html|docs/interactives/w07-brep-pipeline.html]] · [docs/interactives/w07-brep-pipeline.html:43](vscode://file/C:/Users/3agamawy/fieldgeom/docs/interactives/w07-brep-pipeline.html:43)

```html
  L.C.push({t:tC,d:25,c:'cp'},{t:tC+25,d:260,c:'int'},{t:tC+285,d:25,c:'cp'},{t:tC+310,d:sew,c:'sew'});tC+=310+sew;}
```
<!-- context:end -->

## Connections
- [[Each hole cuts the result of the one before, so B-rep Booleans run one after another]] - `rationale_for` [EXTRACTED]
- [[In a field a Boolean is one more max() and an edit changes one number; there is no topology to rebuild]] - `conceptually_related_to` [INFERRED]
- [[interactivesw07-brep-pipeline.html]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Explainer_Pages