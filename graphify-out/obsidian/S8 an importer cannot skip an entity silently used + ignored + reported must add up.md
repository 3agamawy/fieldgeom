---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "No Silent Skips"
location: "L86"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/No_Silent_Skips
---

# S8: an importer cannot skip an entity silently: used + ignored + reported must add up

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** The brief's never fail silently, enforced by a test instead of by care

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Structure
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | S8 | **An importer cannot skip an entity silently: every instance is used, ignored by a stated rule, or reported, and the three counts must add up** | The brief's "never fail silently", enforced by a test instead of by care | Cheap |

Open in VS Code: [docs/DECISIONS.md:86](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:86)

Groups it belongs to:

- Nothing is dropped or guessed: S8, N12 and R1 keep every fault and every unevaluated face visible: with [[N12 a face that cannot be evaluated exactly yet is kept as a bound-only face with a certified bounding volume]], [[R1 a fault is reported at the instance where it is found; what depends on it reports step.unusable]], [[Never fail silently unsupported or malformed STEP entities are reported in the API and UI]]
<!-- context:end -->

## Connections
- [[Accounting]] - `rationale_for` [INFERRED]
- [[Never fail silently is enforced by construction an importer produces data or a Diagnostic for every entity]] - `semantically_similar_to` [INFERRED]
- [[Never fail silently unsupported or malformed STEP entities are reported in the API and UI]] - `references` [EXTRACTED]
- [[Not converted deferred, unsupported and unknown entity types, each with its count]] - `references` [INFERRED]
- [[P1 criterion 7 nothing skipped silently (instances = used + ignored + reported)]] - `semantically_similar_to` [INFERRED]
- [[Structure decisions (S1 to S9)]] - `references` [EXTRACTED]

#graphify/rationale #graphify/INFERRED #community/No_Silent_Skips