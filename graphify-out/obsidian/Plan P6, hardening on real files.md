---
source_file: "docs/plans/P6.md"
type: "document"
community: "Community 274"
location: "L1"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_274
---

# Plan: P6, hardening on real files

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[plansP6|docs/plans/P6.md]]
> **Plan: P6, hardening on real files**
>
> Written 2026-12-09 for unattended runs. Brief section on P6: run on all samples, report which
> entity kinds appear and which are unsupported, and performance on larger assemblies (thousands of
> faces). Added from the owner's tests of the viewer on 2026-12-08 and 2026-12-09: memory, freeform
> points left to the processor, and the overlap check on every solid (A7).
>
> The private notes for this plan are in `samples/P6_PRIVATE.md` (never committed). They name the
> owner's files behind each item and hold their measurements.
>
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
> **The items**
>
> **1. The viewer shares its memory fairly, and says how much it has**
>
> **Wrong:** the service gets one memory limit when it starts and every open file shares it, so one
> large file pushes the others off the GPU, and the page does not say why.
> **Do:** the service learns its limit (from `gentle`'s job object if there is one, else from free
> memory) and keeps a budget per file: a file whose GPU tables do not fit in what is left is told so
> before it is built, and smaller files keep theirs. Closing a file gives its memory back. The page
> shows "memory: used of allowed" and, for a file left to the processor for memory, how much it would
> need.
> **Marks:** with a limit set for the test, opening a large and then a small test part leaves the
> small one on the GPU; closing a file returns its memory (measured); the page shows the numbers; in
> the browser test.
>
> **2. Freeform points left to the processor**
>
> **Wrong:** on one of the owner's parts, more than 2% of the drawing's points were left to the
> processor and took nearly all of the time (numbers in the private notes). Mark F4 of
> `docs/specs/FREEFORM_GPU.md` allows 2%.
>
> *… 71 more lines in the source.*

Open in VS Code: [docs/plans/P6.md:1](vscode://file/C:/Users/3agamawy/fieldgeom/docs/plans/P6.md:1)
<!-- context:end -->

## Connections
- [[Rules for the run]] - `contains` [EXTRACTED]
- [[The items]] - `contains` [EXTRACTED]
- [[plansP6]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_274