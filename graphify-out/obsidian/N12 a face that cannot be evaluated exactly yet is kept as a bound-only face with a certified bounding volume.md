---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Face-Set Leaf and Numerics"
location: "L104"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Face-Set_Leaf_and_Numerics
---

# N12: a face that cannot be evaluated exactly yet is kept as a bound-only face with a certified bounding volume

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** Real files load and are exact where they can be; nothing is dropped or guessed

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Numerics
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | N12 | **A face that cannot be evaluated exactly yet is kept as a bound-only face with a certified bounding volume. Results that could depend on it report status unknown** | Real files load and are exact where they can be. Nothing is dropped or guessed | Moderate |

Open in VS Code: [docs/DECISIONS.md:104](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:104)

Groups it belongs to:

- Nothing is dropped or guessed: S8, N12 and R1 keep every fault and every unevaluated face visible: with [[S8 an importer cannot skip an entity silently used + ignored + reported must add up]], [[R1 a fault is reported at the instance where it is found; what depends on it reports step.unusable]], [[Never fail silently unsupported or malformed STEP entities are reported in the API and UI]]
<!-- context:end -->

## Connections
- [[A3 should B-spline edge curves be handled before P5 Recommendation yes]] - `conceptually_related_to` [INFERRED]
- [[Distance classes per side EXACT, LOWER BOUND, UNKNOWN]] - `references` [INFERRED]
- [[Faces that cannot be evaluated exactly yet are kept as bound-only faces with a certified bounding volume]] - `semantically_similar_to` [INFERRED]
- [[Numerics decisions (N1 to N14)]] - `references` [EXTRACTED]

#graphify/rationale #graphify/INFERRED #community/Face-Set_Leaf_and_Numerics