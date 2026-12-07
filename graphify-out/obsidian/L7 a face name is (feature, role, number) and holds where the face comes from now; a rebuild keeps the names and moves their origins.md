---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 200"
location: "L189"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_200
---

# L7: a face name is (feature, role, number) and holds where the face comes from now; a rebuild keeps the names and moves their origins

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The feature layer, as built in step 2c
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | L5 | **"Not checked" is a state of its own and is never reported as ok**: a ring asked of an imported or a flat face, a face that lies exactly in another face, a required face that has no name, a pattern that does not say what it repeats | Never fail silently: what was not looked at is said | Cheap |

Open in VS Code: [docs/DECISIONS.md:189](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:189)
<!-- context:end -->

## Connections
- [[Face names are stored as data; a name that cannot be found never falls back to the nearest face]] - `references` [EXTRACTED]
- [[feature.h]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_200