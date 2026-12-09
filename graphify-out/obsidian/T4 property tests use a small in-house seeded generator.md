---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 200"
location: "L38"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_200
---

# T4: property tests use a small in-house seeded generator

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** The properties need domain-specific generators and failure output

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Tooling
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | T3 | **Unit tests: GoogleTest, a release archive pinned by its SHA-256 hash, downloaded by CMake at configure time** | Its typed and parameterized suites let one test body run for both scalar types (`double`, `Interval`) and, from M3, for both backends, which is how "the GPU must match the CPU" will be tested. BSD-3-Clause, used only by tests, nothing copied into the repository. Alternatives con …

Open in VS Code: [docs/DECISIONS.md:52](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:52)
<!-- context:end -->

## Connections
- [[Test tiers unit, property quick, property full, samples, Python, benchmark]] - `references` [INFERRED]
- [[Tooling decisions (T1 to T12)]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_200