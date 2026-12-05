---
source_file: "README.md"
type: "concept"
community: "Step 1 Commands and Report"
location: "L103"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Step_1_Commands_and_Report
---

# Measured in December 2026: 184 tests pass on both compilers; 37 public files load with 0 errors and 2,606 warnings

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[README|README.md]] › fieldgeom › Step 1, done: reading and viewing STEP
> Measured in December 2026, with details in [[reportsP1|`docs/reports/P1.md`]]: 184 tests
> pass with MSVC and with clang-cl. The reader loads 37 public sample files (NIST and STEPcode test
> files, which are not part of this repository) with 0 errors and 2,606 warnings: 42 solids, all
> closed, 7,987 faces and 19,265 edges, the slowest file in 0.12 s. One of the files holds only
> tessellated geometry, which is reported and not converted. 18.5% of the faces are not exact yet,
> because they lie on a B-spline surface or have a B-spline edge.

Open in VS Code: [README.md:103](vscode://file/C:/Users/3agamawy/fieldgeom/README.md:103)
<!-- context:end -->

## Connections
- [[P1 pass criteria results all twelve pass (184 of 184 tests on each compiler)]] - `references` [EXTRACTED]
- [[The public files (33 NIST, 4 STEPcode) 42 solids, all closed; 7,987 faces; 19,265 edges; every edge drawn]] - `semantically_similar_to` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Step_1_Commands_and_Report