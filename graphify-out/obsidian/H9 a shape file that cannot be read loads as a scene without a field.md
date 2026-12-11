---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 309"
location: "L176"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_309
---

# H9: a shape file that cannot be read loads as a scene without a field

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Imported solids, scene, queries and slices, as built in step 2a
> | # | Decision | Why | Cost to undo |
> |---|---|---|---|
> | F6 | **Inside or outside by rays: six fixed directions, and a ray is given up when it crosses a face's surface within `4 x tau` of the face's edges, on the face or beside it** | In a file with gaps a ray that close to an edge may pass both faces or neither. Found by the check against real files. A known limit is in `OPEN_QUESTIONS.md`, A6 | Cheap |

Open in VS Code: [docs/DECISIONS.md:176](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:176)
<!-- context:end -->

## Connections
- [[shape_scene()]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_309