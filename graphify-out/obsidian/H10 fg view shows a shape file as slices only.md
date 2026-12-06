---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 124"
location: "L176"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_124
---

# H10: fg view shows a shape file as slices only

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The shape file, as built in step 2b
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | H10 | **`fg view` shows a shape file as slices only, and the page's model tables stay empty** | Agreed in `specs/P2.md` (2b): a shaded picture needs meshing (P4). The tree of the shape comes with the feature layer (2c) | Cheap |

Open in VS Code: [docs/DECISIONS.md:176](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:176)
<!-- context:end -->

## Connections
- [[A shape file has no edges to draw the slices then give the size of the view]] - `references` [INFERRED]
- [[view()]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_124