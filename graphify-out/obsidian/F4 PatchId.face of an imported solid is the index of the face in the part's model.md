---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Real Files Tests"
location: "L147"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Real_Files_Tests
---

# F4: PatchId.face of an imported solid is the index of the face in the part's model

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Imported solids, scene, queries and slices, as built in step 2a
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | F4 | **`PatchId.face` of an imported solid is the index of the face in the part's model** | One number for every solid and every use of the part, and it leads straight to the STEP entity | Moderate: selections will hold it |

Open in VS Code: [docs/DECISIONS.md:147](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:147)
<!-- context:end -->

## Connections
- [[PatchInfo]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Real_Files_Tests