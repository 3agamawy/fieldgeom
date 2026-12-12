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
> | F11 | **`closest_point` gives a point only where the witness check certifies it** | The search that finds it elsewhere is not built. A point that is not certified would be a guess | Cheap |

Open in VS Code: [docs/DECISIONS.md:191](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:191)
<!-- context:end -->

## Connections
- [[history.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_102