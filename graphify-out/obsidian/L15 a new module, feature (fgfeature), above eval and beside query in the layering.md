---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 3"
location: "L197"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_3
---

# L15: a new module, feature (fg::feature), above eval and beside query in the layering

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The feature layer, as built in step 2c
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | L1 | **Features, face names and datums are records beside the graph** (`fg::graph`, `graph/feature.h`) **and are stored in the shape file** (members `datums` and `features`). The file version stays 1: a file without them reads as before | One model and one file. The records add no evaluation code, so no result of the field can change because of them | Medium: files will hold them |

Open in VS Code: [docs/DECISIONS.md:197](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:197)
<!-- context:end -->

## Connections
- [[Module feature (fgfeature, new in step 2c) the state of every feature and the coverage of the surfaces, worked out from the field; the feature records themselves are in graph]] - `references` [EXTRACTED]
- [[featurecheck.h]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_3