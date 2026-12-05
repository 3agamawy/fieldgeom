---
source_file: "docs/specs/P2.md"
type: "concept"
community: "P2 Pass Criteria"
location: "L156"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/P2_Pass_Criteria
---

# P2 criterion 16: bound-only faces never give a confident wrong answer

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsP2|docs/specs/P2.md]] › P2 specification: B-rep to field, CPU float64 reference › 8. Proposed pass criteria
> | # | Criterion | In plain language | Pass |
> |---|---|---|---|
> | 16 | Bound-only faces | an unsupported face never produces a confident wrong answer | far from the face: certified and equal to the full model. Near it: status unknown. No certified result differs from the full model beyond its bound |

Open in VS Code: [docs/specs/P2.md:156](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/P2.md:156)
<!-- context:end -->

## Connections
- [[Faces that cannot be evaluated exactly yet are kept as bound-only faces with a certified bounding volume]] - `references` [INFERRED]
- [[P2 pass criteria (22 checks)]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/P2_Pass_Criteria