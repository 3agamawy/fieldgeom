---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 168"
location: "L204"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_168
---

# E2: a hyperbola is one rational piece of degree 2 in s = tanh(u / 2), a parabola one polynomial piece of degree 2; only add, subtract, multiply, divide and square root

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Edges on B-spline curves, hyperbolas and parabolas, as built in part 2d
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | E1 | **Such an edge is held as Bezier pieces whose control points are small boxes round the exact ones** (`brep/bezier.h`). Nothing is fitted and nothing is replaced by a polyline | The pieces say exactly what the file's numbers say, so the edge adds no error of its own. The nearest point and the crossings with a plane are roots of a polynomial, and those are enclosed with certainty | Medium |

Open in VS Code: [docs/DECISIONS.md:212](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:212)
<!-- context:end -->

## Connections
- [[N5 kernels use only correctly rounded operations]] - `references` [EXTRACTED]
- [[bezier.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_168