---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 13"
location: "L192"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_13
---

# L10: a node whose removal would leave a Boolean with too few inputs cannot be removed alone; a feature whose maker is gone is the state "missing", not a file error

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The feature layer, as built in step 2c
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | L9 | **Undo and redo move along a list of whole shapes. An edit after an undo drops what was undone** | A shape is a value, so there is no inverse operation to get wrong. The architecture's branches are not needed before there is a UI that shows them | Cheap |

Open in VS Code: [docs/DECISIONS.md:192](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:192)
<!-- context:end -->

## Connections
- [[history.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_13