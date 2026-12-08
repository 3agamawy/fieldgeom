---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 178"
location: "L184"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_178
---

# L2: the kinds of feature are a fixed catalogue of 27, each with a rule for how its named faces must show: somewhere, all the way round, or nowhere

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The shape file, as built in step 2b
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | H6 | **Ids are never given out twice, across a save and a load.** The file holds `next_ids` when an id was used and its node or parameter is gone | Persistent identity: a feature or a pick that names node 7 must never find another node under that number | Medium |

Open in VS Code: [docs/DECISIONS.md:184](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:184)
<!-- context:end -->

## Connections
- [[The feature catalogue holes, pockets, slots, steps, bosses, ribs, chamfers, fillets, patterns, shells, drafts, threads and more]] - `references` [EXTRACTED]
- [[feature.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_178