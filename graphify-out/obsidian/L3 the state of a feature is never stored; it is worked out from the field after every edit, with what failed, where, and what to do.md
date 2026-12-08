---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 197"
location: "L185"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_197
---

# L3: the state of a feature is never stored; it is worked out from the field after every edit, with what failed, where, and what to do

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The feature layer, as built in step 2c
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | L2 | **The kinds of feature are a fixed catalogue of 27**, and each says how its named faces must show on the finished part: somewhere, all the way round its axis, or nowhere (an opening). A kind that is not in the catalogue is refused. `base` and `other` are for what is no standard feature | A state can only be worked out against a stated rule. A new kind is one more line | Cheap |

Open in VS Code: [docs/DECISIONS.md:194](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:194)
<!-- context:end -->

## Connections
- [[Every feature has a status after every edit ok, changed, broken, not checked, waiting or missing]] - `references` [EXTRACTED]
- [[featurecheck.h]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_197