---
source_file: "docs/specs/P2.md"
type: "concept"
community: "Face-Set Leaf and Numerics"
location: "L155"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Face-Set_Leaf_and_Numerics
---

# P2 criterion 15: file tolerance, the bound holds on perturbed models

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsP2|docs/specs/P2.md]] › P2 specification: B-rep to field, CPU float64 reference › 8. Proposed pass criteria
> | # | Criterion | In plain language | Pass |
> |---|---|---|---|
> | 15 | File tolerance | a file whose curves are off its surfaces gets a larger bound, and the bound holds | the measured tolerance equals the constructed displacement within rounding, and every result on the perturbed models satisfies its promise against a brute-force reference of the same model: zero failures |

Open in VS Code: [docs/specs/P2.md:155](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/P2.md:155)
<!-- context:end -->

## Connections
- [[N11 the tolerance of a file is measured at import and 2 x tau is part of every error bound]] - `references` [INFERRED]
- [[P2 pass criteria (22 checks)]] - `references` [EXTRACTED]
- [[The error bound of a face-set result rounding + in-trim + file tolerance (2 x tau)]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Face-Set_Leaf_and_Numerics