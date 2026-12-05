---
source_file: "docs/interactives/w06-cpu-gpu-fields.html"
type: "concept"
community: "Explainer Pages"
location: "L40"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Explainer_Pages
---

# Modelled race of an i7-8700K (6 cores, 8 SIMD lanes) and a GTX 1080 (2,560 lanes) rendering one field, from peak specs

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[interactivesw06-cpu-gpu-fields.html|docs/interactives/w06-cpu-gpu-fields.html]] · [docs/interactives/w06-cpu-gpu-fields.html:40](vscode://file/C:/Users/3agamawy/fieldgeom/docs/interactives/w06-cpu-gpu-fields.html:40)

```html
const SPEC={cpu:{32:0.82e12,64:0.41e12,cores:6,w:{32:8,64:4}},gpu:{32:8.9e12,64:0.28e12,lanes:2560,warp:32}};
```
<!-- context:end -->

## Connections
- [[Development machine Windows 10, i7-8700K (6 cores), 16 GB RAM, GTX 1080 with 8 GB]] - `references` [INFERRED]
- [[Four jobs raced, B-rep kernel on CPU against field on GPU build the part, edit every hole, measure 1M scan points, redraw one frame]] - `references` [INFERRED]
- [[Race any two of five chips on the same field, with precision, resolution and face count]] - `semantically_similar_to` [INFERRED]
- [[interactivesw06-cpu-gpu-fields.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/INFERRED #community/Explainer_Pages