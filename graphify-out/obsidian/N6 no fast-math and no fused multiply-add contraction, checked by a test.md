---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 24"
location: "L99"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_24
---

# N6: no fast-math and no fused multiply-add contraction, checked by a test

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Structure
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | S8 | **An importer cannot skip an entity silently: every instance is used, ignored by a stated rule, or reported, and the three counts must add up** | The brief's "never fail silently", enforced by a test instead of by care | Cheap |

Open in VS Code: [docs/DECISIONS.md:99](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:99)
<!-- context:end -->

## Connections
- [[Compiler settings C++20, warnings as errors (W4 WX permissive-), fpprecise, no fast-math]] - `references` [INFERRED]
- [[Floating point (section 6.4) float64, no fast-math, outward rounding with nextafter, degenerate intervals]] - `references` [INFERRED]
- [[N3 intervals round outward with nextafter; the rounding mode is never changed]] - `references` [EXTRACTED]
- [[N5 kernels use only correctly rounded operations]] - `references` [EXTRACTED]
- [[Numerics decisions (N1 to N14)]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_24