---
source_file: "docs/reports/P1.md"
type: "concept"
community: "Fixture Shell Emission"
location: "L20"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Fixture_Shell_Emission
---

# 10,000 corrupted copies: no crash and no hang; 7,443 still gave a part, 9,406 reported an error; 2.7 s

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[reportsP1|docs/reports/P1.md]] › P1 report: STEP reader, `fg inspect`, `fg view` › Pass criteria
> | # | Criterion | Result |
> |---|---|---|
> | 2 | Damaged input: right diagnostic and line; 10,000 corrupted copies | pass: no crash, no hang; 7,443 copies still gave a part, 9,406 reported an error; 2.7 s |

Open in VS Code: [docs/reports/P1.md:20](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/P1.md:20)
<!-- context:end -->

## Connections
- [[P1 criterion 2 damaged input (10,000 randomly corrupted copies, no crash and no hang)]] - `references` [INFERRED]
- [[P1 pass criteria results all twelve pass (184 of 184 tests on each compiler)]] - `references` [EXTRACTED]
- [[reader_fuzz_test.cpp]] - `references` [INFERRED]

#graphify/concept #graphify/INFERRED #community/Fixture_Shell_Emission