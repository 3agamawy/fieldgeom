---
source_file: "docs/specs/P1.md"
type: "concept"
community: "Fixture Shell Emission"
location: "L162"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Fixture_Shell_Emission
---

# P1 criterion 2: damaged input (10,000 randomly corrupted copies, no crash and no hang)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsP1|docs/specs/P1.md]] › P1 specification: STEP reader › 7. Proposed pass criteria
> | # | Criterion | In plain language | Pass |
> |---|---|---|---|
> | 2 | Damaged input | broken files are reported, not crashed on | each damaged file gives the expected diagnostic with the right line number. 10,000 randomly corrupted copies of valid files cause no crash and no hang |

Open in VS Code: [docs/specs/P1.md:162](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/P1.md:162)
<!-- context:end -->

## Connections
- [[10,000 corrupted copies no crash and no hang; 7,443 still gave a part, 9,406 reported an error; 2.7 s]] - `references` [INFERRED]
- [[P1 pass criteria (twelve checks)]] - `references` [EXTRACTED]
- [[part21_test.cpp]] - `implements` [INFERRED]
- [[reader_fuzz_test.cpp]] - `implements` [INFERRED]

#graphify/concept #graphify/INFERRED #community/Fixture_Shell_Emission