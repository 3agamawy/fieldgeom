---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 72"
location: "L215"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_72
---

# E13: on a torus the probes are twelve fixed places and a short step to either side of the middle of every edge; found by four public NIST files where 10 small patches stayed unevaluated

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Edges on B-spline curves, hyperbolas and parabolas, as built in part 2d
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | E5 | **On a sphere or a torus, a face with such edges gets its known point from the boundary point nearest to a probe** (`side_by_nearest`): the probe is on the edge's left or right there. On a torus this is used only below 0.9 of the smaller of the tube's radius and the hole's | The older way needed a circle of the surface that the boundary certainly does not reach. The limit on a torus is the  …

Open in VS Code: [docs/DECISIONS.md:215](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:215)
<!-- context:end -->

## Connections
- [[Two defects found by the public files in part 2d, each fixed with a test a vertex just before a closed curve's seam read as its start, and small torus patches left unevaluated]] - `references` [EXTRACTED]
- [[face_set_build.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_72