---
source_file: ".github/workflows/linux.yml"
type: "code"
community: "Community 189"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_189
---

# linux.yml

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [.github/workflows/linux.yml](vscode://file/C:/Users/3agamawy/fieldgeom/.github/workflows/linux.yml) · 33 lines

Recent commits:

- 2026-12-11 · `0749edafe` · Linux: the build runs on GitHub and passes, with the engine's own length of (x, y)
- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps

Opening comment:

```yaml
# The engine built and tested on Linux with Clang, without a GPU (docs/specs/STEPS_1_TO_7.md,
# step #3, mark 74). Windows with MSVC and clang-cl stays the development build: tools/build.ps1.
```

> [!abstract]- Full source (33 lines)
> ```yaml
> # The engine built and tested on Linux with Clang, without a GPU (docs/specs/STEPS_1_TO_7.md,
> # step #3, mark 74). Windows with MSVC and clang-cl stays the development build: tools/build.ps1.
> name: linux
>
> on:
>   push:
>     branches: [main, "plan/**"]
>   pull_request:
>
> permissions:
>   contents: read
>
> concurrency:
>   group: linux-${{ github.ref }}
>   cancel-in-progress: true
>
> jobs:
>   build-and-test:
>     runs-on: ubuntu-24.04
>     timeout-minutes: 60
>     steps:
>       - uses: actions/checkout@v4
>       - name: Tools
>         run: |
>           sudo apt-get update
>           sudo apt-get install -y --no-install-recommends clang ninja-build python3-numpy
>       - name: Configure
>         run: cmake --preset linux-clang
>       - name: Build
>         # -k 0: go on after an error, so that one run lists every file that does not compile.
>         run: cmake --build --preset linux-clang -- -k 0
>       - name: Test
>         run: ctest --preset linux-clang
> ```
<!-- context:end -->

## Connections
- [[concurrency]] - `contains` [EXTRACTED]
- [[jobs]] - `contains` [EXTRACTED]
- [[name_20]] - `contains` [EXTRACTED]
- [[on_1]] - `contains` [EXTRACTED]
- [[permissions]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_189