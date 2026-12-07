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
> | E6 | **A torus face that is no rectangle in its two angles is tested with three rings** (circles round the axis at fixed tube angles). A point is carried along its tube circle to a ring, then along the ring to a known point, and the side changes with every crossing on the way. The rectangle reading is tried first | A cross hole or a cut gives torus faces whose boundary does not follow the torus' …

Open in VS Code: [docs/DECISIONS.md:215](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:215)
<!-- context:end -->

## Connections
- [[Two defects found by the public files in part 2d, each fixed with a test a vertex just before a closed curve's seam read as its start, and small torus patches left unevaluated]] - `references` [EXTRACTED]
- [[face_set_build.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_72