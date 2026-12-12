---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 102"
location: "L191"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_102
---

# L9: undo and redo move along a list of whole shapes; an edit after an undo drops what was undone

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Imported solids, scene, queries and slices, as built in step 2a
> | # | Decision | Why | Cost to undo |
> |---|---|---|---|
> | F14 | **Determinism is checked against stored digests** (`tests/data/determinism/field.txt`): one per test model, written by one compiler and checked by both. `FG_UPDATE_DIGESTS=1` stores them again after a deliberate change | P2 criterion 20. Any change of a single bit of a result shows up as a failed test | Cheap |

Open in VS Code: [docs/DECISIONS.md:191](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:191)
<!-- context:end -->

## Connections
- [[history.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_102