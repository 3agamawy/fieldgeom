---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Diagnostics Counts"
location: "L182"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Diagnostics_Counts
---

# L1: features, face names and datums are records beside the graph and are stored in the shape file; the file version stays 1

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The feature layer, as built in step 2c
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | L1 | **Features, face names and datums are records beside the graph** (`fg::graph`, `graph/feature.h`) **and are stored in the shape file** (members `datums` and `features`). The file version stays 1: a file without them reads as before | One model and one file. The records add no evaluation code, so no result of the field can change because of them | Medium: files will hold them |

Open in VS Code: [docs/DECISIONS.md:182](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:182)
<!-- context:end -->

## Connections
- [[Features as built in step 2c Feature, FaceName, FaceRef, Datum and a catalogue of 27 kinds in fggraph, stored in the shape file; owner_of and resolve by name only; not built recognition, datu_b82a127e]] - `references` [EXTRACTED]
- [[Reader_1]] - `rationale_for` [INFERRED]
- [[U19 step 2 also gets fields without STEP and a feature layer]] - `references` [EXTRACTED]
- [[feature.h]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Diagnostics_Counts