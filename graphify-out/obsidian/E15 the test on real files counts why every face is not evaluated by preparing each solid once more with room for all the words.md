---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 150"
location: "L217"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_150
---

# E15: the test on real files counts why every face is not evaluated by preparing each solid once more with room for all the words

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Edges on B-spline curves, hyperbolas and parabolas, as built in part 2d
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | E8 | **An edge keeps its own reason, and its face says "an edge of it ..." with it.** The test on real files adds up the faces not evaluated by reason | Never fail silently, and the next thing to build is read off the tally | Cheap |

Open in VS Code: [docs/DECISIONS.md:217](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:217)
<!-- context:end -->

## Connections
- [[P2 criterion 33, real files 0 sign disagreements, every fully certified file still is, no face left out only because of an edge of these kinds]] - `references` [EXTRACTED]
- [[Why the remaining faces are not evaluated 8,312 for their surface kind, 49 for an open boundary, 6 for a hyperbola that is all but two lines, 2 for an edge without a curve; none only for a B-_707224ab]] - `references` [EXTRACTED]
- [[real_files_test.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_150