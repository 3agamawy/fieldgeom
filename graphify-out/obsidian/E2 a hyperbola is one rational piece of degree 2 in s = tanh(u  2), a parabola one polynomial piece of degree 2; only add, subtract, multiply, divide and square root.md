---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 6"
location: "L204"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_6
---

# E2: a hyperbola is one rational piece of degree 2 in s = tanh(u / 2), a parabola one polynomial piece of degree 2; only add, subtract, multiply, divide and square root

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Edges on B-spline curves, hyperbolas and parabolas, as built in part 2d
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | E2 | **A hyperbola is one rational piece of degree 2 in s = tanh(u / 2), a parabola one polynomial piece of degree 2.** Only add, subtract, multiply, divide and square root are used | The kernel's rule (N5): the same bits on every platform (criterion 35). No hyperbolic function is ever called | Cheap |

Open in VS Code: [docs/DECISIONS.md:204](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:204)
<!-- context:end -->

## Connections
- [[N5 kernels use only correctly rounded operations]] - `references` [EXTRACTED]
- [[bezier.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_6