---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 27"
location: "L171"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_27
---

# H6: ids are never given out twice, across a save and a load (next_ids)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The shape file, as built in step 2b
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | H6 | **Ids are never given out twice, across a save and a load.** The file holds `next_ids` when an id was used and its node or parameter is gone | Persistent identity: a feature or a pick that names node 7 must never find another node under that number | Medium |

Open in VS Code: [docs/DECISIONS.md:171](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:171)
<!-- context:end -->

## Connections
- [[Graphrestore()]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_27