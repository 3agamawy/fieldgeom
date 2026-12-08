---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 258"
location: "L145"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_258
---

# F1: a bound-only face is kept as one box; a B-spline surface's numbers are not validated before P5

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Reader, report and view, as built in P1
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | R4 | **B-spline curves of edges are read as data, for drawing and measuring only.** The edge stays "not exact yet" with a warning until P5 | The edge view and the bounding box need them now. Nothing in the field model depends on them yet | Cheap |

Open in VS Code: [docs/DECISIONS.md:145](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:145)
<!-- context:end -->

## Connections
- [[dot-bound_only()]] - `rationale_for` [INFERRED]
- [[As built in step 2 the volume of a bound-only face is one box]] - `references` [INFERRED]
- [[F2 a face on a surface of revolution or extrusion gets no box; its solid has no answer and face_set.unbounded says so]] - `references` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_258