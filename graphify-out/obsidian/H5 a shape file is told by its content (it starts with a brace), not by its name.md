---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Edge Tessellation"
location: "L170"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Edge_Tessellation
---

# H5: a shape file is told by its content (it starts with a brace), not by its name

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The shape file, as built in step 2b
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | H5 | **A shape file is told by its content** (its first character that is not white space is `{`), not by its name | An upload can have any name. A STEP file never starts that way | Cheap |

Open in VS Code: [docs/DECISIONS.md:170](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:170)
<!-- context:end -->

## Connections
- [[Engineload()]] - `rationale_for` [INFERRED]
- [[looks_like_shape()]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Edge_Tessellation