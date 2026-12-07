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
> | E8 | **An edge keeps its own reason, and its face says "an edge of it ..." with it.** The test on real files adds up the faces not evaluated by reason | Never fail silently, and the next thing to build is read off the tally | Cheap |

Open in VS Code: [docs/DECISIONS.md:210](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:210)
<!-- context:end -->

## Connections
- [[face_set_build.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_25