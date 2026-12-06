---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Brief, Phases and Plan"
location: "L154"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Brief_Phases_and_Plan
---

# F11: closest_point gives a point only where the witness check certifies it

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Imported solids, scene, queries and slices, as built in step 2a
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | F11 | **`closest_point` gives a point only where the witness check certifies it** | The search that finds it elsewhere is not built. A point that is not certified would be a guess | Cheap |

Open in VS Code: [docs/DECISIONS.md:154](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:154)
<!-- context:end -->

## Connections
- [[closest_point()]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Brief_Phases_and_Plan