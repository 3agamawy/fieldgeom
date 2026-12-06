---
source_file: "docs/specs/P2.md"
type: "rationale"
community: "Assembly Representation Mapping"
location: "L83"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Assembly_Representation_Mapping
---

# Five independent references: Boolean twin, closed forms, brute force, slow in-trim, ray parity

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** A test never compares the code with itself

> [!quote] [[specsP2|docs/specs/P2.md]] › P2 specification: B-rep to field, CPU float64 reference › 8. Proposed pass criteria
> | # | Criterion | In plain language | Pass |
> |---|---|---|---|
> | 14 | Fallback | where the normal rule cannot decide, the sign is still right | the cylinder-on-slab model: sign equals the Boolean twin's: zero disagreements. On every model, ray parity agrees with the normal rule on random points |

Open in VS Code: [docs/specs/P2.md:156](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/P2.md:156)

Groups it belongs to:

- P2 results are checked against independent references, never against the same code: with [[P2 criterion 7 the sign equals the Boolean twin's at 100,000 points per model]], [[P2 criteria 8 and 9 distance against closed forms and against brute force]], [[P2 criterion 11 the in-trim test against the slow method]], [[P2 criteria 13 and 14 special positions, and the fallback]]
<!-- context:end -->

## Connections
- [[Fallback and independent check ray crossing parity; the generalized winding number is the replacement]] - `references` [INFERRED]
- [[P2 criterion 7 the sign equals the Boolean twin's at 100,000 points per model]] - `references` [EXTRACTED]
- [[Rule 3 references are independent, never the same code path]] - `references` [INFERRED]
- [[specsP2]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Assembly_Representation_Mapping