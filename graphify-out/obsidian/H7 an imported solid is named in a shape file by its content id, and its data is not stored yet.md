---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 3"
location: "L174"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_3
---

# H7: an imported solid is named in a shape file by its content id, and its data is not stored yet

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Reader, report and view, as built in P1
> | # | Decision | Why | Cost to undo |
> |---|---|---|---|
> | R8 | **`fg view` writes one page that holds its data as JSON in inert script blocks, with every "<" escaped, and builds all text with `textContent`** | A name inside an uploaded file must not be able to run as script in the page. Tested with a hostile name | Cheap |

Open in VS Code: [docs/DECISIONS.md:174](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:174)
<!-- context:end -->

## Connections
- [[Large imported data is named by content hash (ResourceId), not stored in the graph]] - `references` [INFERRED]
- [[Part 2b, weaker than asked and not built no store for imported data, empty model tables in the page, fg inspect takes STEP only, no diff]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_3