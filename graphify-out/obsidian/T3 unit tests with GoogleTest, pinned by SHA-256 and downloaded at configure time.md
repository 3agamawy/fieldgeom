---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "GoogleTest and Dependencies"
location: "L36"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/GoogleTest_and_Dependencies
---

# T3: unit tests with GoogleTest, pinned by SHA-256 and downloaded at configure time

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** Typed and parameterized suites run one test body for double and Interval, later for both backends

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Tooling
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | T3 | **Unit tests: GoogleTest, a release archive pinned by its SHA-256 hash, downloaded by CMake at configure time** | Its typed and parameterized suites let one test body run for both scalar types (`double`, `Interval`) and, from M3, for both backends, which is how "the GPU must match the CPU" will be tested. BSD-3-Clause, used only by tests, nothing copied into the repository. Alternatives con …

Open in VS Code: [docs/DECISIONS.md:36](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:36)
<!-- context:end -->

## Connections
- [[GoogleTest 1.18.0 (BSD-3-Clause, tests only)]] - `references` [EXTRACTED]
- [[GoogleTest 1.18.0 is fetched at configure time and pinned by SHA-256; nothing is copied into the repository]] - `semantically_similar_to` [INFERRED]
- [[Tooling decisions (T1 to T12)]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/GoogleTest_and_Dependencies