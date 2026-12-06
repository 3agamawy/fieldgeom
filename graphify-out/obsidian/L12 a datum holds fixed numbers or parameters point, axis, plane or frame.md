---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 87"
location: "L194"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_87
---

# L12: a datum holds fixed numbers or parameters: point, axis, plane or frame

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The feature layer, as built in step 2c
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | L12 | **A datum holds fixed numbers or parameters**: point, axis, plane or frame, in world millimetres | Enough to carry reference geometry through a file. A datum taken from a face (the axis of a hole) needs derived geometry and comes with M7 | Cheap |

Open in VS Code: [docs/DECISIONS.md:194](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:194)
<!-- context:end -->

## Connections
- [[feature.h]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_87