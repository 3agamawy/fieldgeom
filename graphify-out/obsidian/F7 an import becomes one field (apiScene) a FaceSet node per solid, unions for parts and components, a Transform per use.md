---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 132"
location: "L150"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_132
---

# F7: an import becomes one field (api::Scene): a FaceSet node per solid, unions for parts and components, a Transform per use

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Imported solids, scene, queries and slices, as built in step 2a
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | F7 | **An import becomes one field (`api::Scene`): one `FaceSet` node per solid, a part is the union of its solids, a component the union of its part and one `Transform` per child occurrence over the child's shared node, the root the union of the root components** | The graph is the model. A part used many times is stored once | Moderate |

Open in VS Code: [docs/DECISIONS.md:150](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:150)
<!-- context:end -->

## Connections
- [[As built in step 2 an import becomes one field, apiScene]] - `references` [INFERRED]
- [[Scene]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_132