---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 145"
location: "L215"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_145
---

# E13: on a torus the probes are twelve fixed places and a short step to either side of the middle of every edge; found by four public NIST files where 10 small patches stayed unevaluated

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Edges on B-spline curves, hyperbolas and parabolas, as built in part 2d
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | E12 | **The test on real files reports two widest bounds: of all certified points, and of those whose side is known too** | A point can be certified with its side open: a surface point is certainly that near, so the value is zero give or take that distance. Those bounds are distances to the part, not errors, and hid the number that matters | Cheap |

Open in VS Code: [docs/DECISIONS.md:215](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:215)
<!-- context:end -->

## Connections
- [[Two defects found by the public files in part 2d, each fixed with a test a vertex just before a closed curve's seam read as its start, and small torus patches left unevaluated]] - `references` [EXTRACTED]
- [[face_set_build.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_145