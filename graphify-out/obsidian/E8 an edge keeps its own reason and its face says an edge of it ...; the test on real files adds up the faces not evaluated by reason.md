---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 151"
location: "L210"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_151
---

# E8: an edge keeps its own reason and its face says "an edge of it ..."; the test on real files adds up the faces not evaluated by reason

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The shape file, as built in step 2b
> | # | Decision | Why | Cost to undo |
> |---|---|---|---|
> | H7 | **An imported solid is named in a shape file by its content id, and its data is not stored yet.** Loading such a file gives no field and says which solid is missing | The architecture stores imported data beside the file. That store is not needed before parts are saved with their imports (P6) | Cheap |

Open in VS Code: [docs/DECISIONS.md:210](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:210)
<!-- context:end -->

## Connections
- [[face_set_build.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_151