---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 25"
location: "L210"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_25
---

# E8: an edge keeps its own reason and its face says "an edge of it ..."; the test on real files adds up the faces not evaluated by reason

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Edges on B-spline curves, hyperbolas and parabolas, as built in part 2d
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | E7 | **A refused curve whose numbers are sound is boxed by its control points, whatever its degree, and its faces answer bound-only.** One whose numbers are not sound has no box: on a sphere or torus the surface itself bounds the face, on a plane, cylinder or cone nothing does, and the whole solid is left unanswered (`face_set.unbounded`) | A bound-only face is only true inside a box that certai …

Open in VS Code: [docs/DECISIONS.md:210](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:210)
<!-- context:end -->

## Connections
- [[face_set_build.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_25