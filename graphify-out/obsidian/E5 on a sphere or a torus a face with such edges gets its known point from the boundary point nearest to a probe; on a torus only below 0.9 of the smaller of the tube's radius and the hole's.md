---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 25"
location: "L207"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_25
---

# E5: on a sphere or a torus a face with such edges gets its known point from the boundary point nearest to a probe; on a torus only below 0.9 of the smaller of the tube's radius and the hole's

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Edges on B-spline curves, hyperbolas and parabolas, as built in part 2d
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | E5 | **On a sphere or a torus, a face with such edges gets its known point from the boundary point nearest to a probe** (`side_by_nearest`): the probe is on the edge's left or right there. On a torus this is used only below 0.9 of the smaller of the tube's radius and the hole's | The older way needed a circle of the surface that the boundary certainly does not reach. The limit on a torus is the  …

Open in VS Code: [docs/DECISIONS.md:207](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:207)
<!-- context:end -->

## Connections
- [[As built in part 2d edges on B-spline curves, hyperbolas and parabolas; a crossing counts only when it is certain; known places on spheres and tori come from the nearest boundary point; three_0fa2389e]] - `references` [EXTRACTED]
- [[face_set_build.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_25