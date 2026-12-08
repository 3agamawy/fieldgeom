---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 178"
location: "L185"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_178
---

# L3: the state of a feature is never stored; it is worked out from the field after every edit, with what failed, where, and what to do

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The shape file, as built in step 2b
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | H7 | **An imported solid is named in a shape file by its content id, and its data is not stored yet.** Loading such a file gives no field and says which solid is missing | The architecture stores imported data beside the file. That store is not needed before parts are saved with their imports (P6) | Cheap |

Open in VS Code: [docs/DECISIONS.md:185](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:185)
<!-- context:end -->

## Connections
- [[Every feature has a status after every edit ok, changed, broken, not checked, waiting or missing]] - `references` [EXTRACTED]
- [[featurecheck.h]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_178