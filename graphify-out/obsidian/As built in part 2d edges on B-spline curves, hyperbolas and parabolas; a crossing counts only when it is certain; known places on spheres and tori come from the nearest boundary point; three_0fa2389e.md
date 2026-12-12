---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 327"
location: "L381"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_327
---

# As built in part 2d: edges on B-spline curves, hyperbolas and parabolas; a crossing counts only when it is certain; known places on spheres and tori come from the nearest boundary point; three rings test a torus face of any outline

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 4. Imported B-rep: the face-set leaf › 4.3 Is a surface point inside the face?
> **Why small errors here are harmless (my own argument).** Suppose the test can be wrong only for
> points within a distance `delta` of the face's boundary. A foot point wrongly accepted is then
> within `delta` of a real boundary point, so the result is at most `delta` too small. A foot point
> wrongly rejected is within `delta` of a boundary point that the boundary term does find, so the
> result is at most `delta` too large. So `delta` is added to the error bound, and no decision near
> the boundary has to be exact. `delta` is the computed width of the undecided band, plus the file's
> tolerance where the boundary itself is uncertain (section 4.5).

Open in VS Code: [docs/ARCHITECTURE.md:381](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:381)
<!-- context:end -->

## Connections
- [[E4 a crossing of a path with such an edge counts only when it is certain (one simple root strictly inside a piece); the rest is settled by the ends of the stretch or the path answers cannot tell]] - `references` [EXTRACTED]
- [[E5 on a sphere or a torus a face with such edges gets its known point from the boundary point nearest to a probe; on a torus only below 0.9 of the smaller of the tube's radius and the hole's]] - `references` [EXTRACTED]
- [[E6 a torus face that is no rectangle in its two angles is tested with three rings; the rectangle reading is tried first]] - `references` [EXTRACTED]
- [[In-trim test is a surface point inside the face Three-valued, decided along the surface's coordinate curves]] - `references` [EXTRACTED]
- [[bezier.h]] - `rationale_for` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Community_327