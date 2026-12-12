---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 31"
location: "L186"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_31
---

# L4: a face is looked at by sampling the field (20,000 seeded points per primitive, 72 sectors of 5 degrees); an opening narrower than 10 degrees can be missed

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Imported solids, scene, queries and slices, as built in step 2a
> | # | Decision | Why | Cost to undo |
> |---|---|---|---|
> | F6 | **Inside or outside by rays: six fixed directions, and a ray is given up when it crosses a face's surface within `4 x tau` of the face's edges, on the face or beside it** | In a file with gaps a ray that close to an edge may pass both faces or neither. Found by the check against real files. A known limit is in `OPEN_QUESTIONS.md`, A6 | Cheap |

Open in VS Code: [docs/DECISIONS.md:186](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:186)
<!-- context:end -->

## Connections
- [[A narrow break-out can be missed holes of 30.01 and 30.05 mm in the 30 mm block are called ok, 30.2 mm is reported as changed]] - `references` [EXTRACTED]
- [[featurecheck.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_31