---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 120"
location: "L205"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_120
---

# E3: a B-spline curve is evaluated up to degree 16; above it, or with a weight that is not positive, a decreasing knot or missing data, the edge is refused with its own reason

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Edges on B-spline curves, hyperbolas and parabolas, as built in part 2d
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | E3 | **A B-spline curve is evaluated up to degree 16** (`kMaxCurveDegree`). Above it, and when a weight is not positive, a knot decreases or the data is missing, the edge is refused with its own reason | The intervals widen with the degree, and the kernel is tested up to degree 11 (criterion 30). A curve that is refused is said, never guessed | Cheap: one constant, and the test's range with it |

Open in VS Code: [docs/DECISIONS.md:205](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:205)
<!-- context:end -->

## Connections
- [[P2 criterion 34, refusals a negative weight, decreasing knots, a degree above the limit or missing data leave the faces bound-only with the reason named]] - `references` [EXTRACTED]
- [[bezier.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_120