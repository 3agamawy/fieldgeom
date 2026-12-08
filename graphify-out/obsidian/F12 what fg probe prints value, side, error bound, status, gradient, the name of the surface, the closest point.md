---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 212"
location: "L156"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_212
---

# F12: what fg probe prints: value, side, error bound, status, gradient, the name of the surface, the closest point

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Imported solids, scene, queries and slices, as built in step 2a
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | F2 | **A face on a surface of revolution or of extrusion gets no box. Its solid then has no answer anywhere, and `face_set.unbounded` says so** | A box that is too small would certify wrong answers. The profile code these surfaces need comes with P5 or C1 | Cheap |

Open in VS Code: [docs/DECISIONS.md:156](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:156)
<!-- context:end -->

## Connections
- [[The read-out under the pointer point, distance, error bound, status, and the part and face or the graph node that is nearest]] - `references` [INFERRED]
- [[probe.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_212