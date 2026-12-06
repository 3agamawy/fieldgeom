---
source_file: "docs/interactives/w08-brep-vs-field.html"
type: "rationale"
community: "Product Readiness and Identity"
location: "L93"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Product_Readiness_and_Identity
---

# For a plain redraw, cached triangles beat re-evaluating the field; fieldgeom plans a brick cache and meshing for this

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[interactivesw08-brep-vs-field.html|docs/interactives/w08-brep-vs-field.html]] · [docs/interactives/w08-brep-vs-field.html:93](vscode://file/C:/Users/3agamawy/fieldgeom/docs/interactives/w08-brep-vs-field.html:93)

```html
const WHY={make:'Booleans in a B-rep are a chain of topology edits; in a field each hole is one more leaf.',edit:'A B-rep regenerates the whole feature chain; the field changes numbers in its tape and redraws.',insp:'Every scan point is an independent query, the shape of work a GPU is built for.',frame:'For simply redrawing, cached triangles beat re-evaluating a field. fieldgeom plans a brick cach …
```
<!-- context:end -->

## Connections
- [[ADF  brick cache (sparse adaptive structure, derived)]] - `references` [INFERRED]
- [[Mesh extraction dual contouring over boundary cells, with a patch id on every triangle]] - `references` [INFERRED]
- [[interactivesw08-brep-vs-field.html]] - `references` [EXTRACTED]

#graphify/rationale #graphify/INFERRED #community/Product_Readiness_and_Identity