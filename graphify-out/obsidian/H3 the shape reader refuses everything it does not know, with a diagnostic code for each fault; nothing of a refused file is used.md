---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 44"
location: "L168"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_44
---

# H3: the shape reader refuses everything it does not know, with a diagnostic code for each fault; nothing of a refused file is used

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The shape file, as built in step 2b
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | H2 | **A number is written in the shortest form that reads back to the same float64, and minus zero as `-0`** | Saving and loading must not move a single bit of a result (P2 criterion 23). A number that is not finite cannot be written or read | Cheap |

Open in VS Code: [docs/DECISIONS.md:168](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:168)
<!-- context:end -->

## Connections
- [[Reader_1]] - `rationale_for` [INFERRED]
- [[from_json()]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_44