---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 167"
location: "L498"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Community_167
---

# As built in step 2: the volume of a bound-only face is one box

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 4. Imported B-rep: the face-set leaf › 4.6 Faces that cannot be evaluated exactly yet
> As built in step 2: the volume of a bound-only face is one box. For a B-spline surface it is the
> box of its control points, whose numbers are not validated before P5. A face on a surface of
> revolution or of linear extrusion gets no box yet. Such a face is counted as unbounded, the whole
> solid then has no answer anywhere (status `unknown`), and the diagnostic `face_set.unbounded` says
> so. The other diagnostics of this kind are `face_set.bound_only`, `face_set.open` (a shell that is
> not closed: never certified) and `face_set.inside_out`.

Open in VS Code: [docs/ARCHITECTURE.md:498](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:498)
<!-- context:end -->

## Connections
- [[F1 a bound-only face is kept as one box; a B-spline surface's numbers are not validated before P5]] - `references` [INFERRED]

#graphify/concept #graphify/INFERRED #community/Community_167