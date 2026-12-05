---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "GoogleTest and Dependencies"
location: "L37"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/GoogleTest_and_Dependencies
---

# T4: property tests use a small in-house seeded generator

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** The properties need domain-specific generators and failure output

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Tooling
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | T4 | **Property tests: a small in-house seeded generator, no property-testing library** | The properties need domain-specific generators (random field graphs) and domain-specific failure output (the scene). A library would add a dependency for little | Cheap |

Open in VS Code: [docs/DECISIONS.md:37](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:37)
<!-- context:end -->

## Connections
- [[Test tiers unit, property quick, property full, samples, Python, benchmark]] - `references` [INFERRED]
- [[Tooling decisions (T1 to T12)]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/GoogleTest_and_Dependencies