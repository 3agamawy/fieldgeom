---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 344"
location: "L183"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_344
---

# L1: features, face names and datums are records beside the graph and are stored in the shape file; the file version stays 1

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Imported solids, scene, queries and slices, as built in step 2a
> | # | Decision | Why | Cost to undo |
> |---|---|---|---|
> | F13 | **Slices in `fg view`: 5 planes per axis by default (`--slices`, 0 to 25), 81 samples on the longer side, reaching 15% beyond the model. Values are stored exactly (float64), error bounds as float32 rounded up** | A sample on the page must be the probe at its point, bit for bit. A bound rounded up never claims more than the engine does. Pages are about 1.4 to 1.9 MB | Cheap |

Open in VS Code: [docs/DECISIONS.md:183](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:183)
<!-- context:end -->

## Connections
- [[Features as built in step 2c Feature, FaceName, FaceRef, Datum and a catalogue of 27 kinds in fggraph, stored in the shape file; owner_of and resolve by name only; not built recognition, datu_b82a127e]] - `references` [EXTRACTED]
- [[Reader_1]] - `rationale_for` [INFERRED]
- [[U19 step 2 also gets fields without STEP and a feature layer]] - `references` [EXTRACTED]
- [[feature.h]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_344