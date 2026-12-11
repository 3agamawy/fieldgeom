---
source_file: "docs/plans/P6.md"
type: "document"
community: "Community 274"
location: "L11"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_274
---

# Rules for the run

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[plansP6|docs/plans/P6.md]] › Plan: P6, hardening on real files
> **Rules for the run**
>
> Read `CLAUDE.md`, `docs/PROJECT_BRIEF.md` and `docs/reports/VIEWER_FIXES.md` first. Then:
>
> 1. **The computer cannot take a full load.** Every build, test and program goes through
>    `tools/gentle.ps1`, one at a time, never two at once. No `grooved_shaft`. The cap is 10 GB, never
>    more than free memory less 3 GB. If `gentle` allows under 1 GB, wait and try again; if it stays
>    so, write that in the report and stop.
> 2. **Before starting, end any running `fg_service.exe`**, so its memory is free.
> 3. **Commit locally, never push.** Small commits, one concern each, message ending with the
>    `Co-Authored-By` line of the model doing the work. After each commit run
>    `pwsh -NoProfile -File tools/gentle.ps1 pwsh -NoProfile -File graphify-out/refresh.ps1` and commit
>    it as "graphify: refresh after <sha>" (send git's output to a file: it prints a lot).
> 4. **Tests before the change.** Write the test, see it fail, then fix. If a test cannot fail first,
>    say so in the commit.
> 5. **Never state a number that was not measured. No silent failure.**
> 6. **Do not loosen a pass mark.** If one cannot be met, stop that item, write what was measured, and
>    go on with the next item that does not depend on it.
> 7. **Install nothing. No OpenCascade or other B-rep kernel in the engine.** Do not touch `README.md`.
> 8. **The owner's STEP files are secret** (`samples/step/`, and the uploads named in the private
>    notes). Nothing measured on them goes into any committed file, commit message, test name or graph
>    note: no names, numbers, sizes, angles, face or edge ids, counts, codes, and no sentence such as
>    "a private part with ...". Their rows go only into `samples/P6_PRIVATE.md`. Never print a test
>    log of those files; read only pass or fail and the numbers needed. Before the last commit, search
>    every commit since the start of the run for the numbers in `samples/P6_PRIVATE.md`.
> 9. **Stop after item 8.** Do not start Phase 2 or anything else.
>
> Commands, test filters and the browser test are as in `docs/plans/VIEWER_FIXES.md`, "Commands".
> Full suites with both compilers: after item 3, after item 6, and after item 8.
>

Open in VS Code: [docs/plans/P6.md:11](vscode://file/C:/Users/3agamawy/fieldgeom/docs/plans/P6.md:11)
<!-- context:end -->

## Connections
- [[Plan P6, hardening on real files]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_274