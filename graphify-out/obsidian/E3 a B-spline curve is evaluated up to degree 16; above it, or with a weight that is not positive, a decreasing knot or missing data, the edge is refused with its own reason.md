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
> | E2 | **A hyperbola is one rational piece of degree 2 in s = tanh(u / 2), a parabola one polynomial piece of degree 2.** Only add, subtract, multiply, divide and square root are used | The kernel's rule (N5): the same bits on every platform (criterion 35). No hyperbolic function is ever called | Cheap |

Open in VS Code: [docs/DECISIONS.md:205](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:205)
<!-- context:end -->

## Connections
- [[P2 criterion 34, refusals a negative weight, decreasing knots, a degree above the limit or missing data leave the faces bound-only with the reason named]] - `references` [EXTRACTED]
- [[bezier.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_167