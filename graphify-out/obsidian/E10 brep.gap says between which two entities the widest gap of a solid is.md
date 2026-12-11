---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 225"
location: "L212"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_225
---

# E10: brep.gap says between which two entities the widest gap of a solid is

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The feature layer, as built in step 2c
> | # | Decision | Why | Cost to undo |
> |---|---|---|---|
> | L4 | **A face is looked at by sampling the field** (`feature/check.h`): 20,000 seeded points per primitive (4,000 per imported solid) are put on the surface of its leaf, and the whole shape is evaluated there. A point shows when the field is zero within 1e-9 mm and the answer names that face. A round face is cut into 72 sectors of 5 degrees | There is no B-rep to look a face up in, and this uses …

Open in VS Code: [docs/DECISIONS.md:212](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:212)
<!-- context:end -->

## Connections
- [[brepcheck.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_225