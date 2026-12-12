---
source_file: "docs/reports/PHASE_1_5.md"
type: "document"
community: "Community 311"
location: "L311"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_311
---

# Both compilers, the format check and Linux

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[reportsPHASE_1_5|docs/reports/PHASE_1_5.md]] › Phase 1.5, steps #8 to #12 and #23 to #27: results
> **Both compilers, the format check and Linux**
>
> All on 2026-12-11, on the development computer, through `tools/gentle.ps1`, one run at a time,
> on the tree as it stands at the end of the phase.
>
> | Run | Result |
> |---|---|
> | `tools/build.ps1 -Format` (MSVC) | **604 of 604 tests pass.** The format check passes on 253 files |
> | `tools/build.ps1 -Preset clang-cl` | **604 of 604 tests pass** |
> | The page: `npx tsc --noEmit`, `npm test`, `npm run build` | no type error, 32 of 32 unit tests, built (853 kB) |
> | The page in a browser, `apps/web/test/browser.mjs` | every step worked (mark 134) |
> | The Python tests | pass with both compilers, as part of the two suites |
> | Linux, on GitHub | **not run for this phase** when this report was written, because nothing of it was pushed. What was pushed then, the Linux fix of step #3, passes there: 551 of 551 tests. **Added after the push of 2026-12-11:** the Linux run for this phase ended in success, on `main` and on the work branch (commit 7df99710b). Its count of tests was not read |
>
> The suite grew from 551 tests to 604 in this phase. The first format check refused ten files:
> nine of this phase and one header of the Linux fix, which was already pushed. All ten were
> spacing only. They were formatted, the header's correction was pushed, and the three runs at the
> top of the table were made after that.
>

Open in VS Code: [docs/reports/PHASE_1_5.md:311](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/PHASE_1_5.md:311)
<!-- context:end -->

## Connections
- [[Phase 1.5, steps 8 to 12 and 23 to 27 results]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_311