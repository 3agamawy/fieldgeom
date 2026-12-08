---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 110"
location: "L183"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_110
---

# L1: features, face names and datums are records beside the graph and are stored in the shape file; the file version stays 1

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The shape file, as built in step 2b
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | H6 | **Ids are never given out twice, across a save and a load.** The file holds `next_ids` when an id was used and its node or parameter is gone | Persistent identity: a feature or a pick that names node 7 must never find another node under that number | Medium |

Open in VS Code: [docs/DECISIONS.md:183](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:183)
<!-- context:end -->

## Connections
- [[Features as built in step 2c Feature, FaceName, FaceRef, Datum and a catalogue of 27 kinds in fggraph, stored in the shape file; owner_of and resolve by name only; not built recognition, datu_b82a127e]] - `references` [EXTRACTED]
- [[Reader_1]] - `rationale_for` [INFERRED]
- [[U19 step 2 also gets fields without STEP and a feature layer]] - `references` [EXTRACTED]
- [[feature.h]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_110