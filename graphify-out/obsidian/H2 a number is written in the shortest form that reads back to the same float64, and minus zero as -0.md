---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 173"
location: "L169"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_173
---

# H2: a number is written in the shortest form that reads back to the same float64, and minus zero as -0

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Imported solids, scene, queries and slices, as built in step 2a
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | F14 | **Determinism is checked against stored digests** (`tests/data/determinism/field.txt`): one per test model, written by one compiler and checked by both. `FG_UPDATE_DIGESTS=1` stores them again after a deliberate change | P2 criterion 20. Any change of a single bit of a result shows up as a failed test | Cheap |

Open in VS Code: [docs/DECISIONS.md:169](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:169)
<!-- context:end -->

## Connections
- [[P2 criterion 23 a saved shape reads back as the same shape]] - `references` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_173