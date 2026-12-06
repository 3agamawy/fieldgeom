---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 6"
location: "L172"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_6
---

# H7: an imported solid is named in a shape file by its content id, and its data is not stored yet

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The shape file, as built in step 2b
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | H6 | **Ids are never given out twice, across a save and a load.** The file holds `next_ids` when an id was used and its node or parameter is gone | Persistent identity: a feature or a pick that names node 7 must never find another node under that number | Medium |

Open in VS Code: [docs/DECISIONS.md:172](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:172)
<!-- context:end -->

## Connections
- [[Large imported data is named by content hash (ResourceId), not stored in the graph]] - `references` [INFERRED]
- [[Part 2b, weaker than asked and not built no store for imported data, empty model tables in the page, fg inspect takes STEP only, no diff]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_6