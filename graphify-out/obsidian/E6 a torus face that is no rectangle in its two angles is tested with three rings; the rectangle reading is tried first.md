---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 12"
location: "L208"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_12
---

# E6: a torus face that is no rectangle in its two angles is tested with three rings; the rectangle reading is tried first

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The feature layer, as built in step 2c
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | L12 | **A datum holds fixed numbers or parameters**: point, axis, plane or frame, in world millimetres | Enough to carry reference geometry through a file. A datum taken from a face (the axis of a hole) needs derived geometry and comes with M7 | Cheap |

Open in VS Code: [docs/DECISIONS.md:208](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:208)
<!-- context:end -->

## Connections
- [[As built in part 2d edges on B-spline curves, hyperbolas and parabolas; a crossing counts only when it is certain; known places on spheres and tori come from the nearest boundary point; three_0fa2389e]] - `references` [EXTRACTED]
- [[trim.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_12