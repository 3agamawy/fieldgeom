---
source_file: "docs/reports/P1.md"
type: "concept"
community: "Step 1 Commands and Report"
location: "L15"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Step_1_Commands_and_Report
---

# P1 pass criteria results: all twelve pass (184 of 184 tests on each compiler)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[reportsP1|docs/reports/P1.md]] › P1 report: STEP reader, `fg inspect`, `fg view`
> **Pass criteria**
>
> | # | Criterion | Result |
> |---|---|---|
> | 1 | Exchange-file parsing | pass |
> | 2 | Damaged input: right diagnostic and line; 10,000 corrupted copies | pass: no crash, no hang; 7,443 copies still gave a part, 9,406 reported an error; 2.7 s |
> | 3 | Geometry within one unit in the last place | pass, against the generator's own values |
> | 4 | mm, inch and metre models agree | pass |
> | 5 | Topology: closed, oriented, genus; damaged models report their defect | pass |
> | 6 | Assemblies: tree and every transform, both mechanisms | pass |
> | 7 | Nothing skipped silently: instances = read + ignored + reported | pass on 38 generated and 37 real files |
> | 8 | Measured tolerance equals the constructed displacement | pass |
> | 9 | `fg inspect --json` equals the stored report | pass: 38 files, byte for byte, also from the real executable |
> | 10 | Determinism | pass: two runs, eight jobs side by side, and both compilers give the same bytes |
> | 11 | MSVC and clang-cl: no warnings, all tests | pass: 183 of 183 on each, format check clean. 184 of 184 since 2026-12-04, when one test was added for the wording of the index |
> | 12 | Every file under `samples/` loads | pass: 37 files, 0 errors, slowest 0.12 s. Two files of the user's own, added on 2026-12-04, load as well: 0 errors |
>
> Largest file (`nist_ftc_09_asme1_ap242-e1.stp`, 5.83 MB): `fg inspect --json` takes 129 ms for the
> whole program (best of 5) and 24.1 MB peak memory.
>

Open in VS Code: [docs/reports/P1.md:15](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/P1.md:15)
<!-- context:end -->

## Connections
- [[10,000 corrupted copies no crash and no hang; 7,443 still gave a part, 9,406 reported an error; 2.7 s]] - `references` [EXTRACTED]
- [[Measured in December 2026 184 tests pass on both compilers; 37 public files load with 0 errors and 2,606 warnings]] - `references` [EXTRACTED]
- [[P1 pass criteria (twelve checks)]] - `references` [EXTRACTED]
- [[reportsP1]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Step_1_Commands_and_Report