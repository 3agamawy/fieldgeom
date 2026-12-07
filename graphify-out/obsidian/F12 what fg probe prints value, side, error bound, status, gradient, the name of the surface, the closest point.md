---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 162"
location: "L156"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_162
---

# F12: what fg probe prints: value, side, error bound, status, gradient, the name of the surface, the closest point

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Imported solids, scene, queries and slices, as built in step 2a
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | F11 | **`closest_point` gives a point only where the witness check certifies it** | The search that finds it elsewhere is not built. A point that is not certified would be a guess | Cheap |

Open in VS Code: [docs/DECISIONS.md:156](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:156)
<!-- context:end -->

## Connections
- [[The read-out under the pointer point, distance, error bound, status, and the part and face or the graph node that is nearest]] - `references` [INFERRED]
- [[probe.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_162