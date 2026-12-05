---
source_file: "docs/specs/P2.md"
type: "concept"
community: "P2 Pass Criteria"
location: "L151"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/P2_Pass_Criteria
---

# P2 criterion 11: the in-trim test against the slow method

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsP2|docs/specs/P2.md]] › P2 specification: B-rep to field, CPU float64 reference › 8. Proposed pass criteria
> | # | Criterion | In plain language | Pass |
> |---|---|---|---|
> | 11 | In-trim test | a surface point is assigned to the right side of a face boundary | random points on every face, compared with the slow method outside the undecided band: zero disagreements |

Open in VS Code: [docs/specs/P2.md:151](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/P2.md:151)

Groups it belongs to:

- P2 results are checked against independent references, never against the same code: with [[Five independent references Boolean twin, closed forms, brute force, slow in-trim, ray parity]], [[P2 criterion 7 the sign equals the Boolean twin's at 100,000 points per model]], [[P2 criteria 8 and 9 distance against closed forms and against brute force]], [[P2 criteria 13 and 14 special positions, and the fallback]]
<!-- context:end -->

## Connections
- [[In-trim test is a surface point inside the face Three-valued, decided along the surface's coordinate curves]] - `references` [INFERRED]
- [[P2 pass criteria (22 checks)]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/P2_Pass_Criteria