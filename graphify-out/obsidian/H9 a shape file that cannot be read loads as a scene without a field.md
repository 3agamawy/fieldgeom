---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 179"
location: "L176"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_179
---

# H9: a shape file that cannot be read loads as a scene without a field

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The shape file, as built in step 2b
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | H2 | **A number is written in the shortest form that reads back to the same float64, and minus zero as `-0`** | Saving and loading must not move a single bit of a result (P2 criterion 23). A number that is not finite cannot be written or read | Cheap |

Open in VS Code: [docs/DECISIONS.md:176](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:176)
<!-- context:end -->

## Connections
- [[shape_scene()]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_179