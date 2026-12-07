---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 44"
location: "L148"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_44
---

# F4: PatchId.face of an imported solid is the index of the face in the part's model

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Imported solids, scene, queries and slices, as built in step 2a
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | F2 | **A face on a surface of revolution or of extrusion gets no box. Its solid then has no answer anywhere, and `face_set.unbounded` says so** | A box that is too small would certify wrong answers. The profile code these surfaces need comes with P5 or C1 | Cheap |

Open in VS Code: [docs/DECISIONS.md:148](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:148)
<!-- context:end -->

## Connections
- [[PatchInfo]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_44