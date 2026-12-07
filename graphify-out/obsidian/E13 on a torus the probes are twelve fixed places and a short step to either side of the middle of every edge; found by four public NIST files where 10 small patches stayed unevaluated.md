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
> | E11 | **The tolerance of a solid stays one number.** Every answer within about four times that of the surface is a band round zero, everywhere on the solid | Kept as built in 2a. Measured on public files: one fitted edge that misses its surface by 0.05 mm widens the bound of the whole solid to about 0.1 mm. A tolerance for each edge would keep it local. Not built | Medium |

Open in VS Code: [docs/DECISIONS.md:215](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:215)
<!-- context:end -->

## Connections
- [[Two defects found by the public files in part 2d, each fixed with a test a vertex just before a closed curve's seam read as its start, and small torus patches left unevaluated]] - `references` [EXTRACTED]
- [[face_set_build.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_72