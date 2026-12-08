---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 167"
location: "L145"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_167
---

# F1: a bound-only face is kept as one box; a B-spline surface's numbers are not validated before P5

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Reader, report and view, as built in P1
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | R5 | **Bounding boxes hold vertices and edges: exact along lines, circles and ellipses, within a stated chord tolerance along B-splines.** Faces that can bulge beyond their edges are counted, not guessed | An honest box today. The exact box of such faces comes with the field (P2, P5) | Cheap |

Open in VS Code: [docs/DECISIONS.md:145](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:145)
<!-- context:end -->

## Connections
- [[dot-bound_only()]] - `rationale_for` [INFERRED]
- [[As built in step 2 the volume of a bound-only face is one box]] - `references` [INFERRED]
- [[F2 a face on a surface of revolution or extrusion gets no box; its solid has no answer and face_set.unbounded says so]] - `references` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_167