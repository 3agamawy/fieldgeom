---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 87"
location: "L183"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_87
---

# L1: features, face names and datums are records beside the graph and are stored in the shape file; the file version stays 1

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The shape file, as built in step 2b
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | H8 | **There is no checksum.** A changed digit gives another valid shape | The file is meant to be read, edited and compared by people. Measured: of 20,000 copies with one random damage, 19,645 were refused, 355 read as a whole shape, 211 of them a different one | Cheap to add later as an optional member |

Open in VS Code: [docs/DECISIONS.md:183](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:183)
<!-- context:end -->

## Connections
- [[Features as built in step 2c Feature, FaceName, FaceRef, Datum and a catalogue of 27 kinds in fggraph, stored in the shape file; owner_of and resolve by name only; not built recognition, datu_b82a127e]] - `references` [EXTRACTED]
- [[Reader_1]] - `rationale_for` [INFERRED]
- [[U19 step 2 also gets fields without STEP and a feature layer]] - `references` [EXTRACTED]
- [[feature.h]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_87