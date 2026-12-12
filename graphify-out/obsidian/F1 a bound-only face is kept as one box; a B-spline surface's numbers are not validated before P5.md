---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 356"
location: "L145"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_356
---

# F1: a bound-only face is kept as one box; a B-spline surface's numbers are not validated before P5

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Numerics
> | # | Decision | Why | Cost to undo |
> |---|---|---|---|
> | N12 | **A face that cannot be evaluated exactly yet is kept as a bound-only face with a certified bounding volume. Results that could depend on it report status unknown** | Real files load and are exact where they can be. Nothing is dropped or guessed | Moderate |

Open in VS Code: [docs/DECISIONS.md:145](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:145)
<!-- context:end -->

## Connections
- [[dot-bound_only()]] - `rationale_for` [INFERRED]
- [[As built in step 2 the volume of a bound-only face is one box]] - `references` [INFERRED]
- [[F2 a face on a surface of revolution or extrusion gets no box; its solid has no answer and face_set.unbounded says so]] - `references` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_356