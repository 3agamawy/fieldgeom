---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 72"
location: "L211"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_72
---

# E9: the parameter of a vertex on a closed B-spline curve is searched from every low point of a coarse sampling, not from the first; found by a public regression file (31 points with the wrong side)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Edges on B-spline curves, hyperbolas and parabolas, as built in part 2d
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | E7 | **A refused curve whose numbers are sound is boxed by its control points, whatever its degree, and its faces answer bound-only.** One whose numbers are not sound has no box: on a sphere or torus the surface itself bounds the face, on a plane, cylinder or cone nothing does, and the whole solid is left unanswered (`face_set.unbounded`) | A bound-only face is only true inside a box that certai …

Open in VS Code: [docs/DECISIONS.md:211](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:211)
<!-- context:end -->

## Connections
- [[Two defects found by the public files in part 2d, each fixed with a test a vertex just before a closed curve's seam read as its start, and small torus patches left unevaluated]] - `references` [EXTRACTED]
- [[tessellate.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_72