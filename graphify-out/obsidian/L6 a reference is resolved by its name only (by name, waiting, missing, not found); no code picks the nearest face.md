---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 31"
location: "L188"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_31
---

# L6: a reference is resolved by its name only (by name, waiting, missing, not found); no code picks the nearest face

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The shape file, as built in step 2b
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | H5 | **A shape file is told by its content** (its first character that is not white space is `{`), not by its name | An upload can have any name. A STEP file never starts that way | Cheap |

Open in VS Code: [docs/DECISIONS.md:188](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:188)
<!-- context:end -->

## Connections
- [[P2 criterion 27 names and status; a reference is never silently moved to something else]] - `references` [EXTRACTED]
- [[feature.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_31