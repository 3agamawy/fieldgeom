---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 152"
location: "L146"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_152
---

# F2: a face on a surface of revolution or extrusion gets no box; its solid has no answer and face_set.unbounded says so

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Imported solids, scene, queries and slices, as built in step 2a
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | F2 | **A face on a surface of revolution or of extrusion gets no box. Its solid then has no answer anywhere, and `face_set.unbounded` says so** | A box that is too small would certify wrong answers. The profile code these surfaces need comes with P5 or C1 | Cheap |

Open in VS Code: [docs/DECISIONS.md:146](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:146)
<!-- context:end -->

## Connections
- [[A8 what is not evaluated yet besides B-splines, measured on 1,588 public files hyperbola and parabola edges (36 files, in no plan item), surfaces of revolution (18, P5), faulty shells (66, P6_31302bce]] - `references` [EXTRACTED]
- [[F1 a bound-only face is kept as one box; a B-spline surface's numbers are not validated before P5]] - `references` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_152