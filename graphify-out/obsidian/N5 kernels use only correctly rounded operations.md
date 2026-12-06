---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Explainer Pages"
location: "L98"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Explainer_Pages
---

# N5: kernels use only correctly rounded operations

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** Reproducible across compilers, with simple interval enclosures

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Numerics
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | N4 | **The CPU reference evaluates points as degenerate intervals** | The reported error bound is then rigorous. A faster plain-float64 path can be added later and tested against it | Cheap |

Open in VS Code: [docs/DECISIONS.md:101](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:101)
<!-- context:end -->

## Connections
- [[C1 proposed pass criteria the enclosure contains the closed form, half-width 50 nm (1 nm target on the CPU), zero violations, determinism]] - `references` [INFERRED]
- [[E2 a hyperbola is one rational piece of degree 2 in s = tanh(u  2), a parabola one polynomial piece of degree 2; only add, subtract, multiply, divide and square root]] - `references` [EXTRACTED]
- [[Floating point (section 6.4) float64, no fast-math, outward rounding with nextafter, degenerate intervals]] - `references` [INFERRED]
- [[N6 no fast-math and no fused multiply-add contraction, checked by a test]] - `references` [EXTRACTED]
- [[Numerics decisions (N1 to N14)]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Explainer_Pages