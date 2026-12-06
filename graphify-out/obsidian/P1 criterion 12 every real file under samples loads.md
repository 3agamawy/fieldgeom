---
source_file: "docs/specs/P1.md"
type: "concept"
community: "Expected Geometry Data"
location: "L172"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Expected_Geometry_Data
---

# P1 criterion 12: every real file under samples/ loads

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsP1|docs/specs/P1.md]] › P1 specification: STEP reader › 7. Proposed pass criteria
> | # | Criterion | In plain language | Pass |
> |---|---|---|---|
> | 12 | Real files | it survives real exporter output | every file in `samples/` loads without crash or hang, criterion 7 holds for it, and its report is attached. **If no real file is available, the P1 report says so in its first line and P1 is reported as "passed on synthetic files only"** |

Open in VS Code: [docs/specs/P1.md:172](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/P1.md:172)
<!-- context:end -->

## Connections
- [[P1 pass criteria (twelve checks)]] - `references` [EXTRACTED]
- [[Process P9 the public sample files are 33 NIST PMI test cases and files from the implementor forum's test rounds]] - `references` [INFERRED]
- [[The tests are told where samples and the test data live]] - `references` [INFERRED]
- [[real_files_test.cpp]] - `implements` [INFERRED]

#graphify/concept #graphify/INFERRED #community/Expected_Geometry_Data