---
source_file: "docs/specs/P1.md"
type: "concept"
community: "Core Headers and Tests"
location: "L169"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Core_Headers_and_Tests
---

# P1 criterion 9: fg inspect --json equals the stored report

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsP1|docs/specs/P1.md]] › P1 specification: STEP reader › 7. Proposed pass criteria
> | # | Criterion | In plain language | Pass |
> |---|---|---|---|
> | 9 | Inspection tool | the report is right and stable | `fg inspect --json` equals the stored expected report for every test file |

Open in VS Code: [docs/specs/P1.md:169](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/P1.md:169)
<!-- context:end -->

## Connections
- [[P1 pass criteria (twelve checks)]] - `references` [EXTRACTED]
- [[cli_test.cpp]] - `implements` [INFERRED]
- [[fg inspect run as a user starts it on four test models the output equals the stored report byte for byte and the exit code says whether there are errors]] - `semantically_similar_to` [INFERRED]
- [[report_test.cpp]] - `implements` [INFERRED]

#graphify/concept #graphify/INFERRED #community/Core_Headers_and_Tests