---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 188"
location: "L144"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_188
---

# F1: a bound-only face is kept as one box; a B-spline surface's numbers are not validated before P5

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Imported solids, scene, queries and slices, as built in step 2a
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | F1 | **A bound-only face is kept as one box. For a B-spline surface it is the box of its control points, and the surface's numbers are not validated before P5** | A lower bound that holds today. P5 replaces the box by the evaluated face | Cheap |

Open in VS Code: [docs/DECISIONS.md:144](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:144)
<!-- context:end -->

## Connections
- [[dot-bound_only()]] - `rationale_for` [INFERRED]
- [[As built in step 2 the volume of a bound-only face is one box]] - `references` [INFERRED]
- [[F2 a face on a surface of revolution or extrusion gets no box; its solid has no answer and face_set.unbounded says so]] - `references` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_188