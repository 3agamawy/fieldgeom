---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 117"
location: "L212"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_117
---

# E10: brep.gap says between which two entities the widest gap of a solid is

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Edges on B-spline curves, hyperbolas and parabolas, as built in part 2d
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | E9 | **The parameter of a vertex on a closed B-spline curve is searched from every low point of a coarse sampling, not from the first one** (`parameter_of`) | Found by a public regression file: a vertex just before the seam was read as the start, both edges of a rim became the whole curve, and 31 points of one file had the wrong side. Our own fixture `sphere_bands_split_at_seam.stp` holds the ca …

Open in VS Code: [docs/DECISIONS.md:212](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:212)
<!-- context:end -->

## Connections
- [[brepcheck.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_117