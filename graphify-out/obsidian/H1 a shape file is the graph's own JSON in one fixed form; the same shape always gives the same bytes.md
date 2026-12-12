---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 347"
location: "L168"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_347
---

# H1: a shape file is the graph's own JSON in one fixed form; the same shape always gives the same bytes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Reader, report and view, as built in P1
> | # | Decision | Why | Cost to undo |
> |---|---|---|---|
> | R2 | **A part is one group of representations that describe the same shape.** Placements come from the relationship between two representations or from a mapped item, whichever the file uses | Both assembly mechanisms give the same tree. Tested on generated files of both kinds | Moderate |

Open in VS Code: [docs/DECISIONS.md:168](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:168)
<!-- context:end -->

## Connections
- [[As built in step 2b the canonical JSON document is the shape file; diff and the store for imported data are not built yet]] - `references` [EXTRACTED]
- [[Serialization one canonical JSON document that always produces the same bytes]] - `references` [EXTRACTED]
- [[to_json()_1]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_347