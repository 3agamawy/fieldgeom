---
source_file: "docs/interactives/w08-brep-vs-field.html"
type: "rationale"
community: "Explainer Pages"
location: "L93"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Explainer_Pages
---

# In a field a Boolean is one more max() and an edit changes one number; there is no topology to rebuild

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[interactivesw08-brep-vs-field.html|docs/interactives/w08-brep-vs-field.html]] · [docs/interactives/w08-brep-vs-field.html:93](vscode://file/C:/Users/3agamawy/fieldgeom/docs/interactives/w08-brep-vs-field.html:93)

```html
const WHY={make:'Booleans in a B-rep are a chain of topology edits; in a field each hole is one more leaf.',edit:'A B-rep regenerates the whole feature chain; the field changes numbers in its tape and redraws.',insp:'Every scan point is an independent query, the shape of work a GPU is built for.',frame:'For simply redrawing, cached triangles beat re-evaluating a field. fieldgeom plans a brick cach …
```
<!-- context:end -->

## Connections
- [[Field graph nodes primitives, transforms, Booleans, offsets, revolved profile, imported B-rep face sets]] - `references` [INFERRED]
- [[Moving a B-rep kernel onto the GPU does not shorten the chain of Booleans and adds copies]] - `conceptually_related_to` [INFERRED]
- [[Node kinds primitives, Profile2D, Revolve, FaceSet, Transform, Scale, Booleans, Offset, Sweep]] - `conceptually_related_to` [INFERRED]
- [[imgbrep-vs-field.png]] - `references` [EXTRACTED]
- [[interactivesw08-brep-vs-field.html]] - `references` [EXTRACTED]

#graphify/rationale #graphify/INFERRED #community/Explainer_Pages