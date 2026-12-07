---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 150"
location: "L214"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_150
---

# E12: the test on real files reports two widest bounds: of all certified points, and of those whose side is known too

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Edges on B-spline curves, hyperbolas and parabolas, as built in part 2d
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | E5 | **On a sphere or a torus, a face with such edges gets its known point from the boundary point nearest to a probe** (`side_by_nearest`): the probe is on the edge's left or right there. On a torus this is used only below 0.9 of the smaller of the tube's radius and the hole's | The older way needed a circle of the surface that the boundary certainly does not reach. The limit on a torus is the  …

Open in VS Code: [docs/DECISIONS.md:214](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:214)
<!-- context:end -->

## Connections
- [[real_files_test.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_150