---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 82"
location: "L188"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_82
---

# L6: a reference is resolved by its name only (by name, waiting, missing, not found); no code picks the nearest face

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The feature layer, as built in step 2c
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | L5 | **"Not checked" is a state of its own and is never reported as ok**: a ring asked of an imported or a flat face, a face that lies exactly in another face, a required face that has no name, a pattern that does not say what it repeats | Never fail silently: what was not looked at is said | Cheap |

Open in VS Code: [docs/DECISIONS.md:198](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:198)
<!-- context:end -->

## Connections
- [[P2 criterion 27 names and status; a reference is never silently moved to something else]] - `references` [EXTRACTED]
- [[feature.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_82