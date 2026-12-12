---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 327"
location: "L208"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_327
---

# E6: a torus face that is no rectangle in its two angles is tested with three rings; the rectangle reading is tried first

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The shape file, as built in step 2b
> | # | Decision | Why | Cost to undo |
> |---|---|---|---|
> | H5 | **A shape file is told by its content** (its first character that is not white space is `{`), not by its name | An upload can have any name. A STEP file never starts that way | Cheap |

Open in VS Code: [docs/DECISIONS.md:208](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:208)
<!-- context:end -->

## Connections
- [[As built in part 2d edges on B-spline curves, hyperbolas and parabolas; a crossing counts only when it is certain; known places on spheres and tori come from the nearest boundary point; three_0fa2389e]] - `references` [EXTRACTED]
- [[trim.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_327