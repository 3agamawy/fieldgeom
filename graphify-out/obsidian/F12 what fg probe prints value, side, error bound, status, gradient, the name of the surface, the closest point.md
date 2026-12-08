---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 274"
location: "L156"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_274
---

# F12: what fg probe prints: value, side, error bound, status, gradient, the name of the surface, the closest point

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Imported solids, scene, queries and slices, as built in step 2a
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | F1 | **A bound-only face is kept as one box. For a B-spline surface it is the box of its control points, and the surface's numbers are not validated before P5** | A lower bound that holds today. P5 replaces the box by the evaluated face | Cheap |

Open in VS Code: [docs/DECISIONS.md:156](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:156)
<!-- context:end -->

## Connections
- [[The read-out under the pointer point, distance, error bound, status, and the part and face or the graph node that is nearest]] - `references` [INFERRED]
- [[probe.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_274