---
source_file: "docs/plans/VIEWER_FIXES.md"
type: "document"
community: "Community 338"
location: "L1"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_338
---

# Plan: the eleven fixes from the test of the web viewer

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[plansVIEWER_FIXES|docs/plans/VIEWER_FIXES.md]]
> **Plan: the eleven fixes from the test of the web viewer**
>
> Written 2026-12-08 for an unattended overnight run. The owner tested the viewer (P4) on real files
> and found the items below. Do them in this order, one at a time. Each item has what is wrong, where
> to look, what to do, and how to prove it.
>
> The private notes that go with this plan are in `samples/VIEWER_FIXES_PRIVATE.md` (never committed).
> They name the owner's own files that showed each problem. Nothing about those files goes into the
> repository, a commit message, a test name or any service: no names, sizes, shapes or counts.
>
> **Rules for the run**
>
> Read `CLAUDE.md` and `docs/PROJECT_BRIEF.md` first. On top of them:
>
> 1. **The computer cannot take a full load.** Every build, test and program goes through
>    `tools/gentle.ps1`, one at a time. Never two runs at once. No `grooved_shaft` runs.
> 2. **Before starting, free the memory.** A viewer service (`fg_service.exe`) and a Python bridge on
>    port 8765 may still be running from the evening. End both (`Get-Process fg_service`, and the
>    `python` process whose command line holds `share_bridge.py`). About 8 GB free is needed for a
>    full test suite. If `gentle` says under 1 GB is allowed, stop and write that in the report.
> 3. **Commit locally, never push.** Small commits, one concern each, message ending with the
>    `Co-Authored-By` line of the model doing the work. After each commit run
>    `pwsh -NoProfile -File tools/gentle.ps1 pwsh -NoProfile -File graphify-out/refresh.ps1` and
>    commit the result as "graphify: refresh after <sha>". Do not update graph notes by hand.
> 4. **Tests before the change.** Write the failing test first, see it fail, then fix.
> 5. **Never state a number that was not measured.** No silent failure: what cannot be done on the
>    GPU or cannot be proven must be said on the page and in the answer.
> 6. **Do not change a pass mark to make it pass.** If a mark below cannot be met, stop that item,
>    write what was measured, and go on with the next item that does not depend on it.
> 7. **Install nothing.** Node.js is in `D:\node-v26.14.0`, CUDA in `D:\cuda-12.6.2`.
> 8. **Engine-made test parts are fields** (shape files), not STEP. STEP only for supplied files.
>    Public STEP files for tests are in `samples/benchcad` and `tests/data/step`.
> 9. **Stop after item 11.** Do not start P6 or anything else.
>
> **Commands**
>
> ```powershell
> # whole build and tests (long; only at the three checkpoints below)
> pwsh tools/gentle.ps1 pwsh -NoProfile -File tools/build.ps1
> pwsh tools/gentle.ps1 pwsh -NoProfile -File tools/build.ps1 -Preset clang-cl
>
> # a group of tests of the default build (never a colon in the filter; one group per run)
> pwsh tools/gentle.ps1 build/default/tests/fg_tests.exe --gtest_filter="Bricks.*"
>
> # the page
> $env:Path = "D:\node-v26.14.0;" + $env:Path; $env:npm_config_cache = "D:/npm-cache"
> cd apps/web; npm test; npm run build; cd ../..
>
> # the viewer in a real browser, without a window (pictures go to out/web)
> $env:FG_GENTLE_PROCESSORS = 8
> pwsh tools/gentle.ps1 D:/node-v26.14.0/node.exe apps/web/test/browser.mjs build/default/apps/fg_service.exe "C:/Program Files (x86)/Microsoft/Edge/Application/msedge.exe" out/web
> ```
>
> To build one target only, load the compiler environment as `tools/build.ps1` does and run
> `cmake --build build/default --target <name>` under `gentle` with `CMAKE_BUILD_PARALLEL_LEVEL=2`.
> `gentle` does not pass on the child's error output: send it to a file. `.cu` files are not covered
> by the format check. Format with the clang-format of the Visual Studio Build Tools.
>
> **Checkpoints for the full suites with both compilers:** after item 2, after item 5, after item 11.
> Between them run only the test groups an item touches, the page tests and the browser test.
>
> *… 168 more lines in the source.*

Open in VS Code: [docs/plans/VIEWER_FIXES.md:1](vscode://file/C:/Users/3agamawy/fieldgeom/docs/plans/VIEWER_FIXES.md:1)
<!-- context:end -->

## Connections
- [[Rules for the run_1]] - `contains` [EXTRACTED]
- [[The items_1]] - `contains` [EXTRACTED]
- [[What to leave for the owner in the morning]] - `contains` [EXTRACTED]
- [[plansVIEWER_FIXES]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_338