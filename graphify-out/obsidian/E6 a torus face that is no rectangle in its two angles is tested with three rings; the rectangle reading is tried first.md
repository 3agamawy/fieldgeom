---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 25"
location: "L208"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_25
---

# E6: a torus face that is no rectangle in its two angles is tested with three rings; the rectangle reading is tried first

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Edges on B-spline curves, hyperbolas and parabolas, as built in part 2d
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | E6 | **A torus face that is no rectangle in its two angles is tested with three rings** (circles round the axis at fixed tube angles). A point is carried along its tube circle to a ring, then along the ring to a known point, and the side changes with every crossing on the way. The rectangle reading is tried first | A cross hole or a cut gives torus faces whose boundary does not follow the torus' …

Open in VS Code: [docs/DECISIONS.md:208](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:208)
<!-- context:end -->

## Connections
- [[As built in part 2d edges on B-spline curves, hyperbolas and parabolas; a crossing counts only when it is certain; known places on spheres and tori come from the nearest boundary point; three_0fa2389e]] - `references` [EXTRACTED]
- [[trim.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_25