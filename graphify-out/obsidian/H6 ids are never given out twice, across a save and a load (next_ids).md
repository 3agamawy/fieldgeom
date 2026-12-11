---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 35"
location: "L173"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_35
---

# H6: ids are never given out twice, across a save and a load (next_ids)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Imported solids, scene, queries and slices, as built in step 2a
> | # | Decision | Why | Cost to undo |
> |---|---|---|---|
> | F3 | **A solid names itself by a content id: the SHA-256 of a canonical dump of everything its answers depend on, the measured tolerance included.** The `FaceSet` node refers to the solid by it | S9. The same solid is the same resource wherever it comes from, and a change of the geometry is a change of the id | Moderate: saved projects will hold these ids |

Open in VS Code: [docs/DECISIONS.md:173](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:173)
<!-- context:end -->

## Connections
- [[Graphrestore()]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_35