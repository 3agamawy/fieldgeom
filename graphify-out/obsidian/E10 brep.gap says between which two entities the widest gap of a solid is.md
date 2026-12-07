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
> | E8 | **An edge keeps its own reason, and its face says "an edge of it ..." with it.** The test on real files adds up the faces not evaluated by reason | Never fail silently, and the next thing to build is read off the tally | Cheap |

Open in VS Code: [docs/DECISIONS.md:212](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:212)
<!-- context:end -->

## Connections
- [[brepcheck.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_117