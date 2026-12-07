---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 167"
location: "L205"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_167
---

# E3: a B-spline curve is evaluated up to degree 16; above it, or with a weight that is not positive, a decreasing knot or missing data, the edge is refused with its own reason

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Edges on B-spline curves, hyperbolas and parabolas, as built in part 2d
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | E1 | **Such an edge is held as Bezier pieces whose control points are small boxes round the exact ones** (`brep/bezier.h`). Nothing is fitted and nothing is replaced by a polyline | The pieces say exactly what the file's numbers say, so the edge adds no error of its own. The nearest point and the crossings with a plane are roots of a polynomial, and those are enclosed with certainty | Medium |

Open in VS Code: [docs/DECISIONS.md:205](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:205)
<!-- context:end -->

## Connections
- [[P2 criterion 34, refusals a negative weight, decreasing knots, a degree above the limit or missing data leave the faces bound-only with the reason named]] - `references` [EXTRACTED]
- [[bezier.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_167