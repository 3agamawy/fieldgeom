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
> | E13 | **On a torus the probes are twelve fixed places and, besides, a short step to either side of the middle of every edge of the face** | Found by four public NIST files: a small patch of a rounded edge lay where from every fixed place the nearest boundary point was a corner, which says nothing, and 10 such faces stayed unevaluated. Our own fixture `torus_piece.stp` holds the case | Cheap |

Open in VS Code: [docs/DECISIONS.md:215](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:215)
<!-- context:end -->

## Connections
- [[Two defects found by the public files in part 2d, each fixed with a test a vertex just before a closed curve's seam read as its start, and small torus patches left unevaluated]] - `references` [EXTRACTED]
- [[face_set_build.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_145