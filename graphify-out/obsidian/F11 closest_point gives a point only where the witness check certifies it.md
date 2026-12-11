---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 130"
location: "L155"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_130
---

# F11: closest_point gives a point only where the witness check certifies it

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Imported solids, scene, queries and slices, as built in step 2a
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | F10 | **Queries take the compiled program, not a scene object** | There is no spatial index before P3, so a scene would only wrap the program. `ARCHITECTURE.md`, section 10, says where it returns | Cheap |

Open in VS Code: [docs/DECISIONS.md:170](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:170)
<!-- context:end -->

## Connections
- [[closest_point()]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_130