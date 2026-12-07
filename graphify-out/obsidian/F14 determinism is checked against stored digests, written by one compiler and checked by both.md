---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 110"
location: "L158"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_110
---

# F14: determinism is checked against stored digests, written by one compiler and checked by both

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Imported solids, scene, queries and slices, as built in step 2a
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | F7 | **An import becomes one field (`api::Scene`): one `FaceSet` node per solid, a part is the union of its solids, a component the union of its part and one `Transform` per child occurrence over the child's shared node, the root the union of the root components** | The graph is the model. A part used many times is stored once | Moderate |

Open in VS Code: [docs/DECISIONS.md:158](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:158)
<!-- context:end -->

## Connections
- [[determinism_test.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_110