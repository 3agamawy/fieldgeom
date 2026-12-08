---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 261"
location: "L505"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_261
---

# As built in part 2d: a face is bound-only for an edge only when its curve is refused; a refused curve without sound numbers leaves a plane, cylinder or cone face unbounded and its solid unanswered

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 4. Imported B-rep: the face-set leaf › 4.6 Faces that cannot be evaluated exactly yet
> As built in part 2d: a face is no longer bound-only because of a B-spline, hyperbola or parabola
> edge. What remains is an edge whose curve is refused: a B-spline curve above degree 16, with a
> weight that is not positive, with knots that decrease, or without its data. The diagnostic names
> the reason ("an edge of it ..."). A refused curve whose numbers are sound is boxed by its control
> points and its face is bound-only. One whose numbers are not sound has no box: on a sphere or a
> torus the surface bounds the face, on a plane, cylinder or cone the face counts as unbounded and
> the whole solid has no answer (`DECISIONS.md`, E7).

Open in VS Code: [docs/ARCHITECTURE.md:506](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:506)
<!-- context:end -->

## Connections
- [[E7 a refused curve with sound numbers is boxed by its control points and its faces answer bound-only; one without has no box, and on a plane, cylinder or cone the whole solid is left unanswered]] - `references` [EXTRACTED]
- [[Faces that cannot be evaluated exactly yet are kept as bound-only faces with a certified bounding volume]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_261