---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 254"
location: "L148"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_254
---

# F4: PatchId.face of an imported solid is the index of the face in the part's model

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Imported solids, scene, queries and slices, as built in step 2a
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | F3 | **A solid names itself by a content id: the SHA-256 of a canonical dump of everything its answers depend on, the measured tolerance included.** The `FaceSet` node refers to the solid by it | S9. The same solid is the same resource wherever it comes from, and a change of the geometry is a change of the id | Moderate: saved projects will hold these ids |

Open in VS Code: [docs/DECISIONS.md:158](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:158)
<!-- context:end -->

## Connections
- [[PatchInfo]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_254