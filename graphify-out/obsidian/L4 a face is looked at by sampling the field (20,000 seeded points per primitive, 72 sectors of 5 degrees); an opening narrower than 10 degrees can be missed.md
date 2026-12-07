---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 215"
location: "L186"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_215
---

# L4: a face is looked at by sampling the field (20,000 seeded points per primitive, 72 sectors of 5 degrees); an opening narrower than 10 degrees can be missed

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The feature layer, as built in step 2c
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | L2 | **The kinds of feature are a fixed catalogue of 27**, and each says how its named faces must show on the finished part: somewhere, all the way round its axis, or nowhere (an opening). A kind that is not in the catalogue is refused. `base` and `other` are for what is no standard feature | A state can only be worked out against a stated rule. A new kind is one more line | Cheap |

Open in VS Code: [docs/DECISIONS.md:186](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:186)
<!-- context:end -->

## Connections
- [[A narrow break-out can be missed holes of 30.01 and 30.05 mm in the 30 mm block are called ok, 30.2 mm is reported as changed]] - `references` [EXTRACTED]
- [[featurecheck.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_215