---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 24"
location: "L42"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_24
---

# T8: tools/build.ps1 is the entry point on Windows

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** The compiler, CMake and Ninja are installed but not on PATH

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Tooling
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | T3 | **Unit tests: GoogleTest, a release archive pinned by its SHA-256 hash, downloaded by CMake at configure time** | Its typed and parameterized suites let one test body run for both scalar types (`double`, `Interval`) and, from M3, for both backends, which is how "the GPU must match the CPU" will be tested. BSD-3-Clause, used only by tests, nothing copied into the repository. Alternatives con …

Open in VS Code: [docs/DECISIONS.md:42](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:42)
<!-- context:end -->

## Connections
- [[How to build toolsbuild.ps1 (default and clang-cl presets, -Bench, -Format, -Clean)]] - `references` [INFERRED]
- [[Tooling decisions (T1 to T12)]] - `references` [EXTRACTED]
- [[build.ps1]] - `rationale_for` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_24