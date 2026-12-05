---
source_file: "docs/DECISIONS.md"
type: "concept"
community: "Face-Set Leaf and Numerics"
location: "L89"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Face-Set_Leaf_and_Numerics
---

# Numerics decisions (N1 to N14)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Structure
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | S7 | **The STEP reader produces neutral B-rep data (`fg::brep`) and knows nothing about fields. The kernel knows nothing about STEP** | A second CAD format is a second importer. The reader can be tested without the kernel | Moderate |

Open in VS Code: [docs/DECISIONS.md:89](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:89)
<!-- context:end -->

## Connections
- [[N10 the sign of an imported solid comes from the nearest face, edge or vertex; ray parity is the fallback]] - `references` [EXTRACTED]
- [[N11 the tolerance of a file is measured at import and 2 x tau is part of every error bound]] - `references` [EXTRACTED]
- [[N12 a face that cannot be evaluated exactly yet is kept as a bound-only face with a certified bounding volume]] - `references` [EXTRACTED]
- [[N13 the in-trim test is three-valued (inside, outside, undecided), computed on intervals]] - `references` [EXTRACTED]
- [[N14 on the GPU, ranges may come from the value at the cell centre and the rate bound alone]] - `references` [EXTRACTED]
- [[N1 the distance class is tracked per side (outside, inside), with a Lipschitz bound]] - `references` [EXTRACTED]
- [[N2 tape instructions are whole primitives, not arithmetic operations]] - `references` [EXTRACTED]
- [[N3 intervals round outward with nextafter; the rounding mode is never changed]] - `references` [EXTRACTED]
- [[N4 the CPU reference evaluates points as degenerate intervals]] - `references` [EXTRACTED]
- [[N5 kernels use only correctly rounded operations]] - `references` [EXTRACTED]
- [[N6 no fast-math and no fused multiply-add contraction, checked by a test]] - `references` [EXTRACTED]
- [[N7 culling is value-preserving a primitive is dropped only when ranges prove it cannot win]] - `references` [EXTRACTED]
- [[N8 the GPU backend is CUDA 12.x behind the backend interface]] - `references` [EXTRACTED]
- [[N9 an imported solid is one leaf whose value is the exact distance to its trimmed faces]] - `references` [EXTRACTED]
- [[docsDECISIONS]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Face-Set_Leaf_and_Numerics