---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 167"
location: "L146"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_167
---

# F2: a face on a surface of revolution or extrusion gets no box; its solid has no answer and face_set.unbounded says so

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Reader, report and view, as built in P1
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | R9 | **The reader stops after a fixed amount of work per file and says so** | A small hostile file can otherwise ask for unbounded work (one face repeated a million times) | Cheap |

Open in VS Code: [docs/DECISIONS.md:146](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:146)
<!-- context:end -->

## Connections
- [[A8 what is not evaluated yet besides B-splines, measured on 1,588 public files hyperbola and parabola edges (36 files, in no plan item), surfaces of revolution (18, P5), faulty shells (66, P6_31302bce]] - `references` [EXTRACTED]
- [[F1 a bound-only face is kept as one box; a B-spline surface's numbers are not validated before P5]] - `references` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_167