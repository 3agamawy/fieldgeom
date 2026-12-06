---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 117"
location: "L153"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_117
---

# F10: queries take the compiled program, not a scene object

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Imported solids, scene, queries and slices, as built in step 2a
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | F10 | **Queries take the compiled program, not a scene object** | There is no spatial index before P3, so a scene would only wrap the program. `ARCHITECTURE.md`, section 10, says where it returns | Cheap |

Open in VS Code: [docs/DECISIONS.md:153](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:153)
<!-- context:end -->

## Connections
- [[As built in step 2 probe, closest_point, slice_points and slice, all taking the compiled program]] - `references` [INFERRED]
- [[probe()]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_117