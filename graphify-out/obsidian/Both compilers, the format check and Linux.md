---
source_file: "docs/reports/PHASE_2_M1.md"
type: "document"
community: "Community 136"
location: "L159"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_136
---

# Both compilers, the format check and Linux

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[reportsPHASE_2_M1|docs/reports/PHASE_2_M1.md]] › Phase 2, milestone 1: C1 and steps #31, #32 and #33: results
> **Both compilers, the format check and Linux**
>
> All on 2026-12-11, on the development computer, through `tools/gentle.ps1`, one run at a time,
> on the source tree as it stands at the end of the milestone.
>
> | Run | Result |
> |---|---|
> | `tools/build.ps1 -Format` (MSVC 19.37) | **626 of 626 tests pass**, in 1,631 s. No warning. The format check passes on 268 files |
> | `tools/build.ps1 -Preset clang-cl -Format` (Clang 16.0.5) | **626 of 626 tests pass**, in 1,487 s. No warning. The format check passes on 268 files |
> | The two compilers side by side | every line the 22 new tests print is the same from both, digit for digit, but for the seconds of one run (2.19 s and 2.00 s) |
> | The layering check | passes, as part of both suites: `sweep` holds no process term and includes only `core` |
> | The page | not touched in this milestone. Its tests were not run again |
> | Linux, on GitHub | **not run for this milestone**, because nothing of it is pushed. The run for Phase 1.5 (commit 7df99710b) ended in success |
>
> The suite grew from 604 tests to 626: the 22 of this milestone. Three of them take more than 5 s
> and stand in `tests/slow_tests.txt`: of the MSVC run, the 73 slow tests took 1,406 s and the
> other 553 took 223 s. Before the two runs, 13 of the new and changed files were formatted:
> spacing only. The documents were edited after the runs began; no test reads a document.
>

Open in VS Code: [docs/reports/PHASE_2_M1.md:159](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/PHASE_2_M1.md:159)
<!-- context:end -->

## Connections
- [[Phase 2, milestone 1 C1 and steps 31, 32 and 33 results]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_136