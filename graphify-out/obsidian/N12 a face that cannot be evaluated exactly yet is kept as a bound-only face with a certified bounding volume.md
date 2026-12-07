---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 26"
location: "L105"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_26
---

# N12: a face that cannot be evaluated exactly yet is kept as a bound-only face with a certified bounding volume

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** Real files load and are exact where they can be; nothing is dropped or guessed

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Numerics
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | N1 | **Distance class is tracked per side (outside, inside), with a Lipschitz bound** | One class per node hides the most useful fact about stock: its material side is exact. It is also needed to reject offsets that would give the wrong shape | Expensive after M1 |

Open in VS Code: [docs/DECISIONS.md:105](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:105)

Groups it belongs to:

- Nothing is dropped or guessed: S8, N12 and R1 keep every fault and every unevaluated face visible: with [[S8 an importer cannot skip an entity silently used + ignored + reported must add up]], [[R1 a fault is reported at the instance where it is found; what depends on it reports step.unusable]], [[Never fail silently unsupported or malformed STEP entities are reported in the API and UI]]
<!-- context:end -->

## Connections
- [[A3 should B-spline edge curves be handled before P5 Recommendation yes]] - `conceptually_related_to` [INFERRED]
- [[Distance classes per side EXACT, LOWER BOUND, UNKNOWN]] - `references` [INFERRED]
- [[Faces that cannot be evaluated exactly yet are kept as bound-only faces with a certified bounding volume]] - `semantically_similar_to` [INFERRED]
- [[Numerics decisions (N1 to N14)]] - `references` [EXTRACTED]

#graphify/rationale #graphify/INFERRED #community/Community_26