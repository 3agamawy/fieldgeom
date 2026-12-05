---
source_file: "docs/interactives/w11-whole-stack.html"
type: "concept"
community: "Explainer Pages"
location: "L56"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Explainer_Pages
---

# Field throughout: view, machining and inspection all query the one field graph, which keeps face ids and the error bound

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[interactivesw11-whole-stack.html|docs/interactives/w11-whole-stack.html]] · [docs/interactives/w11-whole-stack.html:56](vscode://file/C:/Users/3agamawy/fieldgeom/docs/interactives/w11-whole-stack.html:56)

```html
const RS=[{id:'v',nm:'View',s:'ray-march + brick cache',q:'renders f = 0'},{id:'m',nm:'Machine',s:'toolpaths, engagement',q:'offsets f by tool radius'},{id:'i',nm:'Inspect',s:'scan vs nominal',q:'evaluates f at scan points'}];
```
<!-- context:end -->

## Connections
- [[Every result carries an error bound]] - `references` [INFERRED]
- [[One kernel serves CAD, CAM, CNC and CMM through the same field graph]] - `semantically_similar_to` [INFERRED]
- [[Persistent identity (patch_id) each surface patch maps back to its face and assembly instance]] - `references` [INFERRED]
- [[Translated stack design B-rep, display triangles, CAM mesh, inspection mesh; three conversions, ids lost, errors add up]] - `conceptually_related_to` [EXTRACTED]
- [[imgwhole-stack.png]] - `references` [EXTRACTED]
- [[interactivesw11-whole-stack.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Explainer_Pages