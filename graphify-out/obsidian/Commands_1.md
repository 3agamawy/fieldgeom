---
source_file: "docs/plans/VIEWER_FIXES.md"
type: "document"
community: "Community 447"
location: "L35"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_447
---

# Commands

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[plansVIEWER_FIXES|docs/plans/VIEWER_FIXES.md]] › Plan: the eleven fixes from the test of the web viewer › Rules for the run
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

Open in VS Code: [docs/plans/VIEWER_FIXES.md:35](vscode://file/C:/Users/3agamawy/fieldgeom/docs/plans/VIEWER_FIXES.md:35)
<!-- context:end -->

## Connections
- [[Rules for the run_1]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_447