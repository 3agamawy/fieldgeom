---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 120"
location: "L209"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_120
---

# E7: a refused curve with sound numbers is boxed by its control points and its faces answer bound-only; one without has no box, and on a plane, cylinder or cone the whole solid is left unanswered

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Edges on B-spline curves, hyperbolas and parabolas, as built in part 2d
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | E6 | **A torus face that is no rectangle in its two angles is tested with three rings** (circles round the axis at fixed tube angles). A point is carried along its tube circle to a ring, then along the ring to a known point, and the side changes with every crossing on the way. The rectangle reading is tried first | A cross hole or a cut gives torus faces whose boundary does not follow the torus' …

Open in VS Code: [docs/DECISIONS.md:209](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:209)
<!-- context:end -->

## Connections
- [[As built in part 2d a face is bound-only for an edge only when its curve is refused; a refused curve without sound numbers leaves a plane, cylinder or cone face unbounded and its solid unanswered]] - `references` [EXTRACTED]
- [[Criterion 34 passes four spoiled files leave two faces bound-only with the reason named; on a flat face a curve without sound numbers leaves the whole solid unanswered]] - `references` [EXTRACTED]
- [[P2 criterion 34, refusals a negative weight, decreasing knots, a degree above the limit or missing data leave the faces bound-only with the reason named]] - `references` [EXTRACTED]
- [[Part 2d, weaker than asked and not built a refused curve can cost the whole solid, one tolerance for a solid, the torus rule is my own argument, a near-degenerate hyperbola is refused, nothin_347e2eb4]] - `references` [EXTRACTED]
- [[face_set_build.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_120