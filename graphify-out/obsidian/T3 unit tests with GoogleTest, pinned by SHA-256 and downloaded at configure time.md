---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 36"
location: "L37"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_36
---

# T3: unit tests with GoogleTest, pinned by SHA-256 and downloaded at configure time

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** Typed and parameterized suites run one test body for double and Interval, later for both backends

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Decided by you
> | # | Decision |
> |---|---|
> | U26 | **What the GPU work is for: an AI that optimises toolpaths and designs by running thousands of simulations quickly, 2026-12-07.** So the measure is simulations a second, and the work must be able to spread over many GPUs. The time for one part is not the measure |

Open in VS Code: [docs/DECISIONS.md:37](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:37)
<!-- context:end -->

## Connections
- [[GoogleTest 1.18.0 (BSD-3-Clause, tests only)]] - `references` [EXTRACTED]
- [[GoogleTest 1.18.0 is fetched at configure time and pinned by SHA-256; nothing is copied into the repository]] - `semantically_similar_to` [INFERRED]
- [[Tooling decisions (T1 to T12)]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_36