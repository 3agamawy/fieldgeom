---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 137"
location: "L217"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_137
---

# E15: the test on real files counts why every face is not evaluated by preparing each solid once more with room for all the words

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Edges on B-spline curves, hyperbolas and parabolas, as built in part 2d
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | E5 | **On a sphere or a torus, a face with such edges gets its known point from the boundary point nearest to a probe** (`side_by_nearest`): the probe is on the edge's left or right there. On a torus this is used only below 0.9 of the smaller of the tube's radius and the hole's | The older way needed a circle of the surface that the boundary certainly does not reach. The limit on a torus is the  …

Open in VS Code: [docs/DECISIONS.md:217](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:217)
<!-- context:end -->

## Connections
- [[P2 criterion 33, real files 0 sign disagreements, every fully certified file still is, no face left out only because of an edge of these kinds]] - `references` [EXTRACTED]
- [[Why the remaining faces are not evaluated 8,312 for their surface kind, 49 for an open boundary, 6 for a hyperbola that is all but two lines, 2 for an edge without a curve; none only for a B-_707224ab]] - `references` [EXTRACTED]
- [[real_files_test.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_137