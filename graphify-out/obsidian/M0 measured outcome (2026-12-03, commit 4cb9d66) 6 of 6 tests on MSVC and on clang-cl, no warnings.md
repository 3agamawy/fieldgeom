---
source_file: "docs/specs/M0.md"
type: "concept"
community: "Brief, Phases and Plan"
location: "L57"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# M0 measured outcome (2026-12-03, commit 4cb9d66): 6 of 6 tests on MSVC and on clang-cl, no warnings

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsM0|docs/specs/M0.md]] › M0 specification: repository, build, test runner, benchmark harness
> **Measured outcome (2026-12-03, commit `4cb9d66`)**
>
> Run on the machine described in `ENVIRONMENT.md`, from a clean build directory each time:
>
> | Command | Compiler | Tests | Warnings | Format check | Benchmark document |
> |---|---|---|---|---|---|
> | `./tools/build.ps1 -Clean -Format -Bench` | MSVC 19.37.32825 | 6 of 6 passed | none (`/W4 /WX`) | clean, 7 files | written, empty result list |
> | `./tools/build.ps1 -Preset clang-cl -Clean -Format -Bench` | clang-cl 16.0.5 | 6 of 6 passed | none (`/W4 /WX`) | clean, 7 files | written, empty result list |
>
> The six tests are the version smoke test, the empty-harness check and four unit tests of the
> harness. All five pass criteria are met. The first configure downloads the GoogleTest archive
> (about 0.9 MB), so it needs network access once.

Open in VS Code: [docs/specs/M0.md:57](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/M0.md:57)
<!-- context:end -->

## Connections
- [[docsENVIRONMENT]] - `references` [EXTRACTED]
- [[specsM0]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Brief_Phases_and_Plan