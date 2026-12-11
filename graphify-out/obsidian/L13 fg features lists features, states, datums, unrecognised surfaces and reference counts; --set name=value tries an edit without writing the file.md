---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 344"
location: "L195"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_344
---

# L13: fg features lists features, states, datums, unrecognised surfaces and reference counts; --set name=value tries an edit without writing the file

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The feature layer, as built in step 2c
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | L12 | **A datum holds fixed numbers or parameters**: point, axis, plane or frame, in world millimetres | Enough to carry reference geometry through a file. A datum taken from a face (the axis of a hole) needs derived geometry and comes with M7 | Cheap |

Open in VS Code: [docs/DECISIONS.md:203](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:203)
<!-- context:end -->

## Connections
- [[features.cpp]] - `rationale_for` [INFERRED]
- [[fgmodel.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_344