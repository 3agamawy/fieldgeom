---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 149"
location: "L173"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_149
---

# H6: ids are never given out twice, across a save and a load (next_ids)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The shape file, as built in step 2b
> | # | Decision | Why | Cost to undo |
> |---|---|---|---|
> | H5 | **A shape file is told by its content** (its first character that is not white space is `{`), not by its name | An upload can have any name. A STEP file never starts that way | Cheap |

Open in VS Code: [docs/DECISIONS.md:208](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:208)
<!-- context:end -->

## Connections
- [[Graphrestore()]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_149