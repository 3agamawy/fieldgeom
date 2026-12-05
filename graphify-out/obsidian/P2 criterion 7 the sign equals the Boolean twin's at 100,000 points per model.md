---
source_file: "docs/specs/P2.md"
type: "concept"
community: "Test Plan Rules"
location: "L147"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Test_Plan_Rules
---

# P2 criterion 7: the sign equals the Boolean twin's at 100,000 points per model

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsP2|docs/specs/P2.md]] › P2 specification: B-rep to field, CPU float64 reference › 8. Proposed pass criteria
> | # | Criterion | In plain language | Pass |
> |---|---|---|---|
> | 7 | Sign | inside and outside are never confused | at least 100,000 points per model: the sign equals the Boolean twin's wherever `abs(value) > error_bound`: zero disagreements |

Open in VS Code: [docs/specs/P2.md:147](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/P2.md:147)

Groups it belongs to:

- P2 results are checked against independent references, never against the same code: with [[Five independent references Boolean twin, closed forms, brute force, slow in-trim, ray parity]], [[P2 criteria 8 and 9 distance against closed forms and against brute force]], [[P2 criterion 11 the in-trim test against the slow method]], [[P2 criteria 13 and 14 special positions, and the fallback]]
<!-- context:end -->

## Connections
- [[Five independent references Boolean twin, closed forms, brute force, slow in-trim, ray parity]] - `references` [EXTRACTED]
- [[P2 pass criteria (22 checks)]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Test_Plan_Rules