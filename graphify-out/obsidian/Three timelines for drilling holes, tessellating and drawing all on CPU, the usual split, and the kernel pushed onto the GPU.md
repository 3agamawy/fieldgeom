---
source_file: "docs/interactives/w07-brep-pipeline.html"
type: "concept"
community: "Explainer Pages"
location: "L50"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Explainer_Pages
---

# Three timelines for drilling holes, tessellating and drawing: all on CPU, the usual split, and the kernel pushed onto the GPU

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[interactivesw07-brep-pipeline.html|docs/interactives/w07-brep-pipeline.html]] · [docs/interactives/w07-brep-pipeline.html:50](vscode://file/C:/Users/3agamawy/fieldgeom/docs/interactives/w07-brep-pipeline.html:50)

```html
const NAMES={A:['All on CPU','kernel and software rendering on the CPU'],B:['The usual split','kernel on CPU, GPU only rasterizes'],C:['Kernel pushed onto the GPU','booleans and tessellation on GPU']};
```
<!-- context:end -->

## Connections
- [[Four jobs raced, B-rep kernel on CPU against field on GPU build the part, edit every hole, measure 1M scan points, redraw one frame]] - `semantically_similar_to` [INFERRED]
- [[imgbrep-pipeline.png]] - `references` [EXTRACTED]
- [[interactivesw07-brep-pipeline.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Explainer_Pages