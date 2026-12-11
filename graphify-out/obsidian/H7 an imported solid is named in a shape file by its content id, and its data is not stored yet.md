---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 3"
location: "L174"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_3
---

# H7: an imported solid is named in a shape file by its content id, and its data is not stored yet

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Imported solids, scene, queries and slices, as built in step 2a
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | F14 | **Determinism is checked against stored digests** (`tests/data/determinism/field.txt`): one per test model, written by one compiler and checked by both. `FG_UPDATE_DIGESTS=1` stores them again after a deliberate change | P2 criterion 20. Any change of a single bit of a result shows up as a failed test | Cheap |

Open in VS Code: [docs/DECISIONS.md:174](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:174)
<!-- context:end -->

## Connections
- [[Large imported data is named by content hash (ResourceId), not stored in the graph]] - `references` [INFERRED]
- [[Part 2b, weaker than asked and not built no store for imported data, empty model tables in the page, fg inspect takes STEP only, no diff]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_3