---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 293"
location: "L98"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_293
---

# N5: kernels use only correctly rounded operations

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** Reproducible across compilers, with simple interval enclosures

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Structure
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | S6 | **Every change to a project is a command that produces a new immutable revision. Undo and redo move between revisions** | No inverse operations to write and get wrong. The history is also a script and a recovery journal | Expensive once commands exist |

Open in VS Code: [docs/DECISIONS.md:98](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:98)
<!-- context:end -->

## Connections
- [[C1 proposed pass criteria the enclosure contains the closed form, half-width 50 nm (1 nm target on the CPU), zero violations, determinism]] - `references` [INFERRED]
- [[E2 a hyperbola is one rational piece of degree 2 in s = tanh(u  2), a parabola one polynomial piece of degree 2; only add, subtract, multiply, divide and square root]] - `references` [EXTRACTED]
- [[Floating point (section 6.4) float64, no fast-math, outward rounding with nextafter, degenerate intervals]] - `references` [INFERRED]
- [[N6 no fast-math and no fused multiply-add contraction, checked by a test]] - `references` [EXTRACTED]
- [[Numerics decisions (N1 to N14)]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_293