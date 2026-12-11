---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 225"
location: "L186"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_225
---

# L4: a face is looked at by sampling the field (20,000 seeded points per primitive, 72 sectors of 5 degrees); an opening narrower than 10 degrees can be missed

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The feature layer, as built in step 2c
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | L3 | **The state of a feature is never stored. It is worked out from the field after every edit**: ok, changed, broken, not checked, waiting or missing, with what failed, where, and what to do. The worst finding gives the state | A stored state can be stale. `RFC 0024` of SolidCraft was the model for "what, where, remedy" (idea only) | Cheap |

Open in VS Code: [docs/DECISIONS.md:194](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:194)
<!-- context:end -->

## Connections
- [[A narrow break-out can be missed holes of 30.01 and 30.05 mm in the 30 mm block are called ok, 30.2 mm is reported as changed]] - `references` [EXTRACTED]
- [[featurecheck.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_225