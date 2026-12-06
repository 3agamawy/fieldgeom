---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 129"
location: "L188"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_129
---

# L9: undo and redo move along a list of whole shapes; an edit after an undo drops what was undone

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The feature layer, as built in step 2c
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | L9 | **Undo and redo move along a list of whole shapes. An edit after an undo drops what was undone** | A shape is a value, so there is no inverse operation to get wrong. The architecture's branches are not needed before there is a UI that shows them | Cheap |

Open in VS Code: [docs/DECISIONS.md:188](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:188)
<!-- context:end -->

## Connections
- [[history.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_129