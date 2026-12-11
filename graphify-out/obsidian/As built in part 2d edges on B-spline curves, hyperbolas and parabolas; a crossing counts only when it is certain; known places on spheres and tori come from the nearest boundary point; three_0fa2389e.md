---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 352"
location: "L381"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_352
---

# As built in part 2d: edges on B-spline curves, hyperbolas and parabolas; a crossing counts only when it is certain; known places on spheres and tori come from the nearest boundary point; three rings test a torus face of any outline

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 4. Imported B-rep: the face-set leaf › 4.3 Is a surface point inside the face?
> What P2 supports: on planes, cylinders, cones and spheres, any loops whose edges are lines, circles
> and ellipses. On tori, faces bounded by the torus's own coordinate circles, which is the usual
> fillet patch. Anything else is not guessed at. The face becomes bound-only and is listed.

Open in VS Code: [docs/ARCHITECTURE.md:382](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:382)
<!-- context:end -->

## Connections
- [[E4 a crossing of a path with such an edge counts only when it is certain (one simple root strictly inside a piece); the rest is settled by the ends of the stretch or the path answers cannot tell]] - `references` [EXTRACTED]
- [[E5 on a sphere or a torus a face with such edges gets its known point from the boundary point nearest to a probe; on a torus only below 0.9 of the smaller of the tube's radius and the hole's]] - `references` [EXTRACTED]
- [[E6 a torus face that is no rectangle in its two angles is tested with three rings; the rectangle reading is tried first]] - `references` [EXTRACTED]
- [[In-trim test is a surface point inside the face Three-valued, decided along the surface's coordinate curves]] - `references` [EXTRACTED]
- [[bezier.h]] - `rationale_for` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Community_352