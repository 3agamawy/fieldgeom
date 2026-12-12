---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 151"
location: "L149"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_151
---

# F5: a cone face that holds its apex with no vertex or edge there reaches the apex

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Imported solids, scene, queries and slices, as built in step 2a
> | # | Decision | Why | Cost to undo |
> |---|---|---|---|
> | F4 | **`PatchId.face` of an imported solid is the index of the face in the part's model** | One number for every solid and every use of the part, and it leads straight to the STEP entity | Moderate: selections will hold it |

Open in VS Code: [docs/DECISIONS.md:181](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:181)
<!-- context:end -->

## Connections
- [[Builder_2]] - `rationale_for` [INFERRED]
- [[Two defects were found by the check on real files and fixed, each with a test of its own]] - `references` [EXTRACTED]
- [[holds_apex()]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_151