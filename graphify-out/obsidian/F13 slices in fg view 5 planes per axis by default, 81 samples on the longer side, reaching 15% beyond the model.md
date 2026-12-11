---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 266"
location: "L157"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_266
---

# F13: slices in fg view: 5 planes per axis by default, 81 samples on the longer side, reaching 15% beyond the model

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Imported solids, scene, queries and slices, as built in step 2a
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | F4 | **`PatchId.face` of an imported solid is the index of the face in the part's model** | One number for every solid and every use of the part, and it leads straight to the STEP entity | Moderate: selections will hold it |

Open in VS Code: [docs/DECISIONS.md:157](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:157)
<!-- context:end -->

## Connections
- [[Slices cuts through the field, evaluated by the engine when the page was written; every value is the engine's own number with all its bits, and the page only colours them]] - `references` [INFERRED]
- [[plan_slices()]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_266