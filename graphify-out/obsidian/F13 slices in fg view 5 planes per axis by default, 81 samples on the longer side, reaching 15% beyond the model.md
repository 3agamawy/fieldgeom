---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 159"
location: "L156"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_159
---

# F13: slices in fg view: 5 planes per axis by default, 81 samples on the longer side, reaching 15% beyond the model

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Imported solids, scene, queries and slices, as built in step 2a
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | F13 | **Slices in `fg view`: 5 planes per axis by default (`--slices`, 0 to 25), 81 samples on the longer side, reaching 15% beyond the model. Values are stored exactly (float64), error bounds as float32 rounded up** | A sample on the page must be the probe at its point, bit for bit. A bound rounded up never claims more than the engine does. Pages are about 1.4 to 1.9 MB | Cheap |

Open in VS Code: [docs/DECISIONS.md:156](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:156)
<!-- context:end -->

## Connections
- [[Slices cuts through the field, evaluated by the engine when the page was written; every value is the engine's own number with all its bits, and the page only colours them]] - `references` [INFERRED]
- [[plan_slices()]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_159