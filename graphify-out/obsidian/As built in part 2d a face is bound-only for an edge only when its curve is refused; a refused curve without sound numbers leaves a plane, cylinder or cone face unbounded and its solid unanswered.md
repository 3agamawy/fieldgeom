---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 242"
location: "L505"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_242
---

# As built in part 2d: a face is bound-only for an edge only when its curve is refused; a refused curve without sound numbers leaves a plane, cylinder or cone face unbounded and its solid unanswered

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 4. Imported B-rep: the face-set leaf › 4.6 Faces that cannot be evaluated exactly yet
> As built in step 2: the volume of a bound-only face is one box. For a B-spline surface it is the
> box of its control points, whose numbers are not validated before P5. A face on a surface of
> revolution or of linear extrusion gets no box yet. Such a face is counted as unbounded, the whole
> solid then has no answer anywhere (status `unknown`), and the diagnostic `face_set.unbounded` says
> so. The other diagnostics of this kind are `face_set.bound_only`, `face_set.open` (a shell that is
> not closed: never certified) and `face_set.inside_out`.

Open in VS Code: [docs/ARCHITECTURE.md:505](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:505)
<!-- context:end -->

## Connections
- [[E7 a refused curve with sound numbers is boxed by its control points and its faces answer bound-only; one without has no box, and on a plane, cylinder or cone the whole solid is left unanswered]] - `references` [EXTRACTED]
- [[Faces that cannot be evaluated exactly yet are kept as bound-only faces with a certified bounding volume]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_242