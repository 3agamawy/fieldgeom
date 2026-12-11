---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 151"
location: "L210"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_151
---

# E8: an edge keeps its own reason and its face says "an edge of it ..."; the test on real files adds up the faces not evaluated by reason

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The feature layer, as built in step 2c
> | # | Decision | Why | Cost to undo |
> |---|---|---|---|
> | L2 | **The kinds of feature are a fixed catalogue of 27**, and each says how its named faces must show on the finished part: somewhere, all the way round its axis, or nowhere (an opening). A kind that is not in the catalogue is refused. `base` and `other` are for what is no standard feature | A state can only be worked out against a stated rule. A new kind is one more line | Cheap |

Open in VS Code: [docs/DECISIONS.md:210](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:210)
<!-- context:end -->

## Connections
- [[face_set_build.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_151