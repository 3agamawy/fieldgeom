---
source_file: "docs/specs/P2.md"
type: "concept"
community: "P2 Pass Criteria"
location: "L148"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/P2_Pass_Criteria
---

# P2 criteria 8 and 9: distance against closed forms and against brute force

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsP2|docs/specs/P2.md]] › P2 specification: B-rep to field, CPU float64 reference › 8. Proposed pass criteria
> | # | Criterion | In plain language | Pass |
> |---|---|---|---|
> | 8 | Distance against closed forms | for the simple shapes the distance equals the textbook formula | box, cylinder, sphere, torus: difference within the two reported bounds at every point: zero failures |

Open in VS Code: [docs/specs/P2.md:148](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/P2.md:148)

Groups it belongs to:

- P2 results are checked against independent references, never against the same code: with [[Five independent references Boolean twin, closed forms, brute force, slow in-trim, ray parity]], [[P2 criterion 7 the sign equals the Boolean twin's at 100,000 points per model]], [[P2 criterion 11 the in-trim test against the slow method]], [[P2 criteria 13 and 14 special positions, and the fallback]]
<!-- context:end -->

## Connections
- [[P2 pass criteria (22 checks)]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/P2_Pass_Criteria