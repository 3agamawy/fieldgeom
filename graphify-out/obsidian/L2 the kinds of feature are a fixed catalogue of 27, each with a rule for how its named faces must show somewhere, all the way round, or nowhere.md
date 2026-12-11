---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 213"
location: "L184"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_213
---

# L2: the kinds of feature are a fixed catalogue of 27, each with a rule for how its named faces must show: somewhere, all the way round, or nowhere

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The feature layer, as built in step 2c
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | L1 | **Features, face names and datums are records beside the graph** (`fg::graph`, `graph/feature.h`) **and are stored in the shape file** (members `datums` and `features`). The file version stays 1: a file without them reads as before | One model and one file. The records add no evaluation code, so no result of the field can change because of them | Medium: files will hold them |

Open in VS Code: [docs/DECISIONS.md:192](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:192)
<!-- context:end -->

## Connections
- [[The feature catalogue holes, pockets, slots, steps, bosses, ribs, chamfers, fillets, patterns, shells, drafts, threads and more]] - `references` [EXTRACTED]
- [[feature.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_213