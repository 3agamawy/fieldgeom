---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Exchange-File Records"
location: "L172"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Exchange-File_Records
---

# H7: an imported solid is named in a shape file by its content id, and its data is not stored yet

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The shape file, as built in step 2b
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | H7 | **An imported solid is named in a shape file by its content id, and its data is not stored yet.** Loading such a file gives no field and says which solid is missing | The architecture stores imported data beside the file. That store is not needed before parts are saved with their imports (P6) | Cheap |

Open in VS Code: [docs/DECISIONS.md:172](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:172)
<!-- context:end -->

## Connections
- [[Large imported data is named by content hash (ResourceId), not stored in the graph]] - `references` [INFERRED]
- [[Part 2b, weaker than asked and not built no store for imported data, empty model tables in the page, fg inspect takes STEP only, no diff]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Exchange-File_Records