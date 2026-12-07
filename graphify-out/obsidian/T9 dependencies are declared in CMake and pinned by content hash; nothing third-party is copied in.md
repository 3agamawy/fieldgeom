---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 36"
location: "L43"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_36
---

# T9: dependencies are declared in CMake and pinned by content hash; nothing third-party is copied in

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Tooling
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | T3 | **Unit tests: GoogleTest, a release archive pinned by its SHA-256 hash, downloaded by CMake at configure time** | Its typed and parameterized suites let one test body run for both scalar types (`double`, `Interval`) and, from M3, for both backends, which is how "the GPU must match the CPU" will be tested. BSD-3-Clause, used only by tests, nothing copied into the repository. Alternatives con …

Open in VS Code: [docs/DECISIONS.md:43](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:43)
<!-- context:end -->

## Connections
- [[Ask before copying third-party code or adopting a constraining licence; prefer permissive ones]] - `references` [INFERRED]
- [[GoogleTest 1.18.0 is fetched at configure time and pinned by SHA-256; nothing is copied into the repository]] - `references` [EXTRACTED]
- [[Tooling decisions (T1 to T12)]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_36