---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 380"
location: "L127"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_380
---

# R1: a fault is reported at the instance where it is found; what depends on it reports step.unusable

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** One fault gives one message at the place to look

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Structure
> | # | Decision | Why | Cost to undo |
> |---|---|---|---|
> | S8 | **An importer cannot skip an entity silently: every instance is used, ignored by a stated rule, or reported, and the three counts must add up** | The brief's "never fail silently", enforced by a test instead of by care | Cheap |

Open in VS Code: [docs/DECISIONS.md:127](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:127)

Groups it belongs to:

- Nothing is dropped or guessed: S8, N12 and R1 keep every fault and every unevaluated face visible: with [[S8 an importer cannot skip an entity silently used + ignored + reported must add up]], [[N12 a face that cannot be evaluated exactly yet is kept as a bound-only face with a certified bounding volume]], [[Never fail silently unsupported or malformed STEP entities are reported in the API and UI]]
<!-- context:end -->

## Connections
- [[Diagnostics]] - `rationale_for` [INFERRED]
- [[Reader, report and view decisions as built in P1 (R1 to R9)]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_380