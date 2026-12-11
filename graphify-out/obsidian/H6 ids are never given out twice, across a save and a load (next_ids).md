---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 35"
location: "L173"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_35
---

# H6: ids are never given out twice, across a save and a load (next_ids)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Imported solids, scene, queries and slices, as built in step 2a
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | F13 | **Slices in `fg view`: 5 planes per axis by default (`--slices`, 0 to 25), 81 samples on the longer side, reaching 15% beyond the model. Values are stored exactly (float64), error bounds as float32 rounded up** | A sample on the page must be the probe at its point, bit for bit. A bound rounded up never claims more than the engine does. Pages are about 1.4 to 1.9 MB | Cheap |

Open in VS Code: [docs/DECISIONS.md:173](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:173)
<!-- context:end -->

## Connections
- [[Graphrestore()]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_35