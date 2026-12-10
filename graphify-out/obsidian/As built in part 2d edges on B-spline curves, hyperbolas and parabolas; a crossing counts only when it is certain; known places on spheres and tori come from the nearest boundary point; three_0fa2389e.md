---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 150"
location: "L381"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_150
---

# As built in part 2d: edges on B-spline curves, hyperbolas and parabolas; a crossing counts only when it is certain; known places on spheres and tori come from the nearest boundary point; three rings test a torus face of any outline

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 4. Imported B-rep: the face-set leaf › 4.3 Is a surface point inside the face?
> **The box of a face** (`plans/VIEWER_FIXES.md`, item 1) is the box of its edges: of the stretch
> each edge covers, never of its whole curve, since a short edge on a long ellipse was found to give
> a box metres tall. A cylinder or a cone face is also cut down to the band of its surface between
> its lowest and highest boundary point. The box takes in the apex of a cone only when the apex may
> belong to the face. That is decided once, when the solid is prepared: when the boundary keeps well
> clear of the apex and lies on one half of the cone, the apex belongs to the face exactly when the
> boundary goes around the axis an odd number of times, counted on pieces of the edges that each turn
> less than half a turn about the axis. The same answer serves the in-trim test for every point of
> the surface nearer to the apex than half that clearance (fixture `cone_two_cuts.stp`, whose cut
> takes the apex away). Otherwise the apex is taken in unless the in-trim test says for certain that
> it is outside. The box is grown by the solid's gap and the rounding of frames, as the slack is
> (section 4.5), and the box that `fg inspect` reports also adds the apex when the face's loops go
> around the axis an odd number of times. Spheres and tori still get the box of the whole surface.

Open in VS Code: [docs/ARCHITECTURE.md:381](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:381)
<!-- context:end -->

## Connections
- [[E4 a crossing of a path with such an edge counts only when it is certain (one simple root strictly inside a piece); the rest is settled by the ends of the stretch or the path answers cannot tell]] - `references` [EXTRACTED]
- [[E5 on a sphere or a torus a face with such edges gets its known point from the boundary point nearest to a probe; on a torus only below 0.9 of the smaller of the tube's radius and the hole's]] - `references` [EXTRACTED]
- [[E6 a torus face that is no rectangle in its two angles is tested with three rings; the rectangle reading is tried first]] - `references` [EXTRACTED]
- [[In-trim test is a surface point inside the face Three-valued, decided along the surface's coordinate curves]] - `references` [EXTRACTED]
- [[bezier.h]] - `rationale_for` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Community_150