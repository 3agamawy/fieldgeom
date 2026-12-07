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

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The feature layer, as built in step 2c
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | L4 | **A face is looked at by sampling the field** (`feature/check.h`): 20,000 seeded points per primitive (4,000 per imported solid) are put on the surface of its leaf, and the whole shape is evaluated there. A point shows when the field is zero within 1e-9 mm and the answer names that face. A round face is cut into 72 sectors of 5 degrees | There is no B-rep to look a face up in, and this uses …

Open in VS Code: [docs/DECISIONS.md:188](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:188)
<!-- context:end -->

## Connections
- [[P2 criterion 27 names and status; a reference is never silently moved to something else]] - `references` [EXTRACTED]
- [[feature.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_31