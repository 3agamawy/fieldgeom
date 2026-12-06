---
source_file: "docs/specs/P1.md"
type: "concept"
community: "Fixture Shell Emission"
location: "L165"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Fixture_Shell_Emission
---

# P1 criterion 5: topology checks (closed, oriented, genus; damaged models report their defect)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsP1|docs/specs/P1.md]] › P1 specification: STEP reader › 7. Proposed pass criteria
> | # | Criterion | In plain language | Pass |
> |---|---|---|---|
> | 5 | Topology checks | a valid solid is recognized as valid and a broken one as broken | every valid model: closed, oriented, expected genus (0, 1 or 2). Every damaged model: the expected defect is reported |

Open in VS Code: [docs/specs/P1.md:165](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/P1.md:165)
<!-- context:end -->

## Connections
- [[P1 pass criteria (twelve checks)]] - `references` [EXTRACTED]
- [[reader_test.cpp]] - `implements` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Fixture_Shell_Emission